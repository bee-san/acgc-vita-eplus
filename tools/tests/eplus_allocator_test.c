/* Production allocator regression. Host32 OS fixtures are single-threaded;
 * the allocator implementation and public block layouts are included intact. */
#define _GNU_SOURCE
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#include "libc64/__osMalloc.h"

static unsigned locks, unlocks;
static OSTime ticks;

OSId osGetThreadId(OSThread* thread) { assert(thread == NULL); return 1; }
OSTime osGetTime(void) { return ++ticks; }

void osCreateMesgQueue(OSMessageQueue* queue, OSMessage message, int capacity) {
    assert(capacity == OS_MESG_BLOCK);
    memset(queue, 0, sizeof(*queue));
    queue->msgArray = message;
    queue->msgCount = capacity;
}

int osSendMesg(OSMessageQueue* queue, OSMessage message, int flags) {
    assert(flags == OS_MESG_BLOCK && queue->msgCount == 1 && queue->usedCount == 0);
    queue->msgArray[0] = message;
    queue->usedCount = 1;
    locks++;
    return 0;
}

int osRecvMesg(OSMessageQueue* queue, OSMessage* message, int flags) {
    assert(flags == OS_MESG_BLOCK && queue->msgCount == 1 && queue->usedCount == 1);
    if (message != NULL) *message = queue->msgArray[0];
    queue->usedCount = 0;
    unlocks++;
    return 0;
}

void OSReport(const char* format, ...) { (void)format; }
_Noreturn void OSPanic(const char* file, int line, const char* format, ...) {
    (void)file; (void)line; (void)format;
    /* Panic terminates this test process, as the real OS terminates execution.
     * A parent process checks this dedicated status for corruption cases. */
    _exit(86);
}

#include "../../src/static/libc64/__osMalloc.c"

_Static_assert(sizeof(void*) == 4, "test requires host32");
_Static_assert(sizeof(OSMemBlock) == 0x30, "production block layout");
_Static_assert(sizeof(OSArena) == 0x2C, "production arena layout");

static void expect_free_panic(OSArena* arena, void* pointer) {
    pid_t child = fork();
    assert(child >= 0);
    if (child == 0) {
        __osFree(arena, pointer);
        _exit(87);
    }
    int status;
    assert(waitpid(child, &status, 0) == child);
    assert(WIFEXITED(status) && WEXITSTATUS(status) == 86);
}

static void valid(OSArena* arena) {
    assert(__osCheckArena(arena) == FALSE);
    assert(arena->lockQueue.usedCount == 0 && locks == unlocks);
}

static void same_bytes(const void* data, unsigned length, u8 byte) {
    const u8* p = data;
    for (unsigned i = 0; i < length; i++) assert(p[i] == byte);
}

int main(void) {
    enum { ARENA_SIZE = 0x10000 };
    void* requested = (void*)(uintptr_t)0x875F0000;
    void* mapping = mmap(requested, ARENA_SIZE, PROT_READ | PROT_WRITE,
                         MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0);
    assert(mapping == requested);
    assert((uintptr_t)mapping >= 0x83000000 && (uintptr_t)mapping < 0xA0000000);
    OSArena arena;
    __osMallocInit(&arena, mapping, ARENA_SIZE);
    assert(__osMallocIsInitalized(&arena));
    assert((uintptr_t)arena.head >= PLATFORM_VALID_PTR_LO && (uintptr_t)arena.head <= PLATFORM_VALID_PTR_HI);
    valid(&arena);
    u32 initial = __osGetTotalFreeSize(&arena);
    assert(initial == ARENA_SIZE - sizeof(OSMemBlock));

    void* first = __osMalloc(&arena, 128);
    void* aligned = __osMallocAlign(&arena, 257, 256);
    void* reverse = __osMallocR(&arena, 160);
    assert(first && aligned && reverse && ((uintptr_t)aligned & 255) == 0);
    assert(__osGetMemBlockSize(&arena, first) >= 128);
    assert(__osGetMemBlockSize(&arena, aligned) >= 257);
    memset(first, 0x31, 128); memset(aligned, 0x52, 257); memset(reverse, 0x73, 160);
    valid(&arena);

    void* grown = __osRealloc(&arena, first, 1024);
    assert(grown != NULL);
    same_bytes(grown, 128, 0x31);
    same_bytes(aligned, 257, 0x52);
    same_bytes(reverse, 160, 0x73);
    valid(&arena);
    void* shrunk = __osRealloc(&arena, grown, 64);
    assert(shrunk != NULL);
    same_bytes(shrunk, 64, 0x31);
    valid(&arena);

    __osFree(&arena, aligned); __osFree(&arena, reverse); __osFree(&arena, shrunk);
    valid(&arena);
    assert(arena.head->free && arena.head->prev == NULL && arena.head->next == NULL);
    assert(__osGetTotalFreeSize(&arena) == initial);

    /* Bounded arena exhaustion must leave all prior allocations valid. */
    void* allocations[128]; unsigned count = 0;
    while (count < 128 && (allocations[count] = __osMalloc(&arena, 1024)) != NULL) count++;
    assert(count > 0 && count < 128 && __osMalloc(&arena, ARENA_SIZE) == NULL);
    for (unsigned i = 0; i < count; i++) __osFree(&arena, allocations[i]);
    valid(&arena);
    assert(__osGetTotalFreeSize(&arena) == initial && arena.head->next == NULL);

    /* Public metadata checks and panic paths must still reject corruption. */
    void* a = __osMalloc(&arena, 128);
    void* b = __osMalloc(&arena, 128);
    assert(a && b);
    OSMemBlock* block = OS_MALLOC_DATA2BLOCK(a);
    s16 magic = block->magic;
    block->magic ^= 1;
    assert(__osGetMemBlockSize(&arena, a) == -1);
    expect_free_panic(&arena, a);
    block->magic = magic;
    valid(&arena);

    OSMemBlock* next = block->next;
    OSMemBlock* saved_prev = next->prev;
    next->prev = NULL;
    assert(__osGetMemBlockSize(&arena, a) == -1);
    expect_free_panic(&arena, a);
    next->prev = saved_prev;
    valid(&arena);

    OSMemBlock* second = OS_MALLOC_DATA2BLOCK(b);
    OSMemBlock* previous = second->prev;
    OSMemBlock* saved_next = previous->next;
    previous->next = NULL;
    assert(__osGetMemBlockSize(&arena, b) == -1);
    expect_free_panic(&arena, b);
    previous->next = saved_next;
    valid(&arena);

    u32 saved_size = block->size;
    block->size = 0x2000000;
    assert(__osGetMemBlockSize(&arena, a) == -1);
    block->size = saved_size;
    block->free = 2;
    assert(__osGetMemBlockSize(&arena, a) == -1);
    block->free = FALSE;
    OSMemBlock* saved_link = block->next;
    block->next = (OSMemBlock*)(uintptr_t)(PLATFORM_VALID_PTR_LO - 4);
    assert(__osGetMemBlockSize(&arena, a) == -1);
    block->next = saved_link;
    valid(&arena);
    __osFree(&arena, a); __osFree(&arena, b);
    assert(__osGetTotalFreeSize(&arena) == initial && arena.head->next == NULL);
    __osMallocCleanup(&arena);
    assert(!__osMallocIsInitalized(&arena) && arena.head == NULL);
    assert(locks == unlocks);
    assert(munmap(mapping, ARENA_SIZE) == 0);
    puts("host32 production allocator at0x875F0000: allocate/aligned/reverse/realloc/exhaust/free/coalesce passed; corrupted magic/next/prev panic, size/free/range rejection passed");
    return 0;
}

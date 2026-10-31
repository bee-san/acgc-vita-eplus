#include "pc_ac_dialogue.h"
#include "pc_ac_dialogue_map.h"

#ifdef TARGET_VITA
#include <psp2/kernel/clib.h>
#endif

/* Rubi's existing CALL source captures at most 512 bytes including NUL. */
#define PC_AC_DIALOGUE_CAPACITY 512
static char pending[PC_AC_DIALOGUE_CAPACITY];
static char published[PC_AC_DIALOGUE_CAPACITY];
static unsigned length;
static int capturing;
static int truncated;
/* Set while a page is still being typed (or after the window closed): the next
 * complete page is published even when its text equals the previous page. */
static int fresh_page = 1;

/* Retain the generic CALL source as well as the verified observer below. */
__attribute__((noinline, noclone, used, externally_visible))
void pc_ac_dialogue_copy(const char* text, unsigned count) {
#ifdef TARGET_VITA
    char* result = sceClibStrncpy(published, text, count);
    __asm__ volatile("" : : "r"(result) : "memory");
#else
    unsigned i;
    for (i = 0; i < count; i++) {
        published[i] = text[i];
    }
#endif
}

#if defined(TARGET_VITA) && defined(__arm__)
/* A stable hook ABI: r0 is the bounded UTF-8 page, r1 includes its NUL. The
 * first 16 bytes contain no address relocations or PC-relative instructions.
 * The verified profile checks the module NID and these exact bytes. Its
 * 8-byte trampoline contains only PUSH/MOV; the call lies after the signature.
 * Saving two registers preserves the AAPCS 8-byte stack alignment. */
void pc_ac_dialogue_observe(const char* text, unsigned count);
__asm__(
    ".pushsection .text.pc_ac_dialogue_observe,\"ax\",%progbits\n"
    ".balign 4\n"
    ".thumb\n"
    ".global pc_ac_dialogue_observe\n"
    ".type pc_ac_dialogue_observe,%function\n"
    ".thumb_func\n"
    "pc_ac_dialogue_observe:\n"
    "push {r4,lr}\n"
    "mov r4,r0\n"
    "mov r4,r4\n"
    "mov r4,r4\n"
    "mov r4,r4\n"
    "mov r4,r4\n"
    "mov r4,r4\n"
    "mov r4,r4\n"
    "bl pc_ac_dialogue_copy\n"
    "pop {r4,pc}\n"
    ".size pc_ac_dialogue_observe,.-pc_ac_dialogue_observe\n"
    ".popsection\n");
#else
static void pc_ac_dialogue_observe(const char* text, unsigned count) {
    pc_ac_dialogue_copy(text, count);
}
#endif

void pc_ac_dialogue_begin(void) {
    length = 0;
    pending[0] = '\0';
    capturing = 1;
    truncated = 0;
}

void pc_ac_dialogue_glyph(unsigned bank, unsigned code) {
    uint32_t value;
    unsigned count;
    char bytes[4];

    if (!capturing || truncated || bank >= 3 || code >= 256) {
        return;
    }
    value = pc_ac_dialogue_unicode[bank][code];
    if (value == 0 || (value < 0x20 && value != '\n')) {
        return;
    }
    if (value < 0x80) {
        count = 1;
        bytes[0] = value;
    } else if (value < 0x800) {
        count = 2;
        bytes[0] = 0xC0 | (value >> 6);
        bytes[1] = 0x80 | (value & 0x3F);
    } else if (value < 0x10000) {
        count = 3;
        bytes[0] = 0xE0 | (value >> 12);
        bytes[1] = 0x80 | ((value >> 6) & 0x3F);
        bytes[2] = 0x80 | (value & 0x3F);
    } else {
        count = 4;
        bytes[0] = 0xF0 | (value >> 18);
        bytes[1] = 0x80 | ((value >> 12) & 0x3F);
        bytes[2] = 0x80 | ((value >> 6) & 0x3F);
        bytes[3] = 0x80 | (value & 0x3F);
    }
    if (count >= PC_AC_DIALOGUE_CAPACITY - length) {
        truncated = 1;
        return;
    }
    for (unsigned i = 0; i < count; i++) {
        pending[length++] = bytes[i];
    }
    pending[length] = '\0';
}

void pc_ac_dialogue_newline(void) {
    pc_ac_dialogue_glyph(0, 205);
}

void pc_ac_dialogue_clear(void) {
    capturing = 0;
    fresh_page = 1;
    length = 0;
    pending[0] = '\0';
    published[0] = '\0';
    /* Rubi's existing CALL prefilter refuses empty text. Do not send fake
     * Japanese sentinels: its last captured line may remain until a new line. */
}

/* r6 (2026-10-31): publish once per page, when the typewriter has finished
 * (mMsg NORMAL state), instead of every typewriter prefix. r5 called the
 * observer for each newly revealed character, so readers saw dozens of partial
 * pages, and a page repeating the previous page's text was never republished. */
void pc_ac_dialogue_end(int page_state) {
    unsigned i;
    capturing = 0;
    while (length && (pending[length - 1] == '\n' || pending[length - 1] == ' ')) {
        pending[--length] = '\0';
    }
    if (length == 0) {
        pc_ac_dialogue_clear();
        return;
    }
    if (page_state == PC_AC_DIALOGUE_TYPING) {
        fresh_page = 1;
        return;
    }
    if (page_state != PC_AC_DIALOGUE_COMPLETE) {
        return;
    }
    if (!fresh_page) {
        for (i = 0; pending[i] == published[i]; i++) {
            if (pending[i] == '\0') {
                return;
            }
        }
    }
    fresh_page = 0;
    pc_ac_dialogue_observe(pending, length + 1);
}

const char* pc_ac_dialogue_current(void) {
    return published;
}

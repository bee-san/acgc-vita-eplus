/* Native implementations of library entry points absent from the decomp. */
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include "JSystem/JKernel/JKRFileLoader.h"
#include "JSystem/JKernel/JKRHeap.h"
#include "JSystem/JUtility/JUTException.h"

extern "C" void pc_log_error(const char* fmt, ...);
#ifdef TARGET_VITA
extern "C" void vita_fatal_dialog_and_exit(const char* message);
#endif

extern "C" int JC__JKRReadResource(void* dst, size_t size, const char* path, int expand) {
    return (int)JKRReadResource(dst, (u32)size, path, (JKRExpandSwitch)expand);
}

bool JKRHeap::dump_sort() {
    return dump();
}

void JUTException::panic_f(const char* file, int line, const char* format, ...) {
    char detail[384];
    char message[512];
    va_list args;
    va_start(args, format);
    vsnprintf(detail, sizeof(detail), format, args);
    va_end(args);
    snprintf(message, sizeof(message), "%s:%d: %s", file, line, detail);
    pc_log_error("[e+] JSystem panic: %s\n", message);
#ifdef TARGET_VITA
    vita_fatal_dialog_and_exit(message);
#endif
    abort();
}

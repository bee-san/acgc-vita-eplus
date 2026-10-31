#!/usr/bin/env python3
"""Run the production native allocator under host32 ASan/UBSan without SDL/GX."""

from pathlib import Path
import re
import subprocess
import tempfile


ROOT = Path(__file__).resolve().parents[2]


def main():
    types = (ROOT / 'include/types.h').read_text()
    align = '\n'.join(line for line in types.splitlines() if line.startswith(('#define ALIGN_PREV(', '#define ALIGN_NEXT(')))
    platform = (ROOT / 'pc/include/pc_platform.h').read_text()
    bounds = re.search(r'#ifdef TARGET_VITA\s+(#define PLATFORM_VALID_PTR_LO[^\n]+)\s+(#define PLATFORM_VALID_PTR_HI[^\n]+)', platform)
    assert bounds is not None
    fixtures = {
        'types.h': '''#ifndef ALLOCATOR_TEST_TYPES_H
#define ALLOCATOR_TEST_TYPES_H
#include <stdint.h>
#include <string.h>
typedef int8_t s8; typedef uint8_t u8; typedef int16_t s16; typedef uint16_t u16;
typedef int32_t s32; typedef uint32_t u32; typedef int64_t s64; typedef uint64_t u64;
typedef float f32; typedef double f64; typedef int BOOL;
#define TRUE 1
#define FALSE 0
''' + align + '\n#endif\n',
        'dolphin/os/OSThread.h': '''#ifndef ALLOCATOR_TEST_OS_THREAD_H
#define ALLOCATOR_TEST_OS_THREAD_H
#include "types.h"
typedef struct OSThread OSThread;
typedef struct { OSThread *head, *tail; } OSThreadQueue;
#endif
''',
        'dolphin/os.h': '''#include "types.h"
#define OS_BASE_CACHED 0x80000000u
#define OSTicksToMicroseconds(ticks) ((ticks)*8 / (162000000/4/125000))
void OSReport(const char*, ...);
_Noreturn void OSPanic(const char*, int, const char*, ...);
''',
        'libultra/libultra.h': '''#include "types.h"
#include "libultra/osMesg.h"
#include "libultra/osThread.h"
#include "dolphin/os/OSTime.h"
OSTime osGetTime(void);
''',
        # Keep exact production Vita bounds; full platform header also brings in
        # unrelated SDL/GX declarations. No allocator algorithm is stubbed.
        'pc_platform.h': '#include <stdint.h>\n' + bounds[1] + '\n' + bounds[2] + '\n',
    }
    with tempfile.TemporaryDirectory(prefix='eplus-allocator-') as directory:
        work = Path(directory)
        for name, body in fixtures.items():
            path = work / name
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_text(body)
        executable = work / 'allocator-test'
        subprocess.run(['cc', '-m32', '-std=gnu11', '-O1', '-g', '-fno-pie', '-no-pie',
                        '-fsanitize=address,undefined', '-fno-omit-frame-pointer', '-DTARGET_PC', '-DTARGET_VITA',
                        '-I'+str(work), '-I'+str(ROOT / 'include'),
                        str(ROOT / 'tools/tests/eplus_allocator_test.c'), '-o', str(executable)], check=True)
        subprocess.run([str(executable)], check=True)


if __name__ == '__main__':
    main()

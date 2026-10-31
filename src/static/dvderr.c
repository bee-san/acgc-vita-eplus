/* Host/Vita disc-image errors use the platform dialog, not USA disc artwork. */
#include "dvderr.h"
#include "dolphin/dvd.h"
#include <stdio.h>
#include <stdlib.h>

void dvderr_init(void) {}

int dvderr_draw(void) {
    int status = DVDGetDriveStatus();
    if (status == DVD_STATE_END || status == DVD_STATE_BUSY) return FALSE;
#ifdef TARGET_VITA
    {
        extern void vita_fatal_dialog_and_exit(const char* message);
        vita_fatal_dialog_and_exit("Cannot read the Animal Forest e+ disc image.");
    }
#else
    fprintf(stderr, "Animal Forest e+ disc image error: %d\n", status);
    exit(EXIT_FAILURE);
#endif
    return TRUE;
}

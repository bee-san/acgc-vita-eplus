/* Native adapter for the optional GameCube controller-port GBA link.
 * No physical JoyBus endpoint exists on Vita. Preserve the public polling
 * protocol and original disconnected terminal results; never synthesize data. */
#include "GBA2/gba2.h"

int Port = -1;
static unsigned int connection_attempts;

void mGcgba_Init(void) { Port = -1; }
void mGcgba_InitVar(void) { connection_attempts = 0; Port = -1; }
void mGcgba_EndComm(void) { Port = -1; }
void mGcgba_Finish(void) { mGcgba_EndComm(); }

int mGcgba_ConnectEnabled(void) {
    Port = -1;
    if (connection_attempts < GBA2_CONNECTED_TRIES) {
        ++connection_attempts;
        return GBA2_GBA_STATE_TRANSMITTING;
    }
    return GBA2_GBA_STATE_ERROR;
}

static int no_gba(void) { Port = -1; return GBA2_GBA_STATE_ERROR; }
int mGcgba_Boot(u8* data, size_t size) { (void)data; (void)size; return no_gba(); }
int mGcgba_IsEditor(void) { return no_gba(); }
int mGcgba_IsIsland(void) { return no_gba(); }
int mGcgba_IsGame(void) { return no_gba(); }
int mGcgba_Recv(u8* buffer, size_t size) { (void)buffer; (void)size; return no_gba(); }
int mGcgba_Read(u8* buffer, size_t size, u8 type) {
    (void)buffer; (void)size; (void)type; return no_gba();
}
int mGcgba_CheckRecv(u8* buffer, size_t size) { (void)buffer; (void)size; return no_gba(); }
int mGcgba_Send(u8* buffer, size_t size) { (void)buffer; (void)size; return no_gba(); }
int mGcgba_SendGame(u8* buffer, size_t size, u8 type) {
    (void)buffer; (void)size; (void)type; return no_gba();
}
int mGcgba_send_eAppri(u8* program, size_t size) {
    (void)program; (void)size;
    Port = -1;
    /* This API has a distinct status enum: zero means success here. */
    return GBA2_EAPPLI_FAILURE_NO_GBA;
}

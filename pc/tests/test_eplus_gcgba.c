#include "GBA2/gba2.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

extern int mGcgba_IsGame(void);
extern int mGcgba_SendGame(u8*, size_t, u8);

int main(void) {
    u8 buffer[64];
    unsigned int i;
    memset(buffer, 0xA5, sizeof(buffer));
    mGcgba_Init();
    assert(Port == -1);
    mGcgba_InitVar();
    for (i = 0; i < GBA2_CONNECTED_TRIES; ++i) {
        assert(mGcgba_ConnectEnabled() == GBA2_GBA_STATE_TRANSMITTING);
        assert(Port == -1);
    }
    for (i = 0; i < 5; ++i) assert(mGcgba_ConnectEnabled() == GBA2_GBA_STATE_ERROR);
    assert(mGcgba_Boot(buffer, sizeof(buffer)) == GBA2_GBA_STATE_ERROR);
    assert(mGcgba_IsEditor() == GBA2_GBA_STATE_ERROR);
    assert(mGcgba_IsIsland() == GBA2_GBA_STATE_ERROR);
    assert(mGcgba_IsGame() == GBA2_GBA_STATE_ERROR);
    assert(mGcgba_Recv(buffer, sizeof(buffer)) == GBA2_GBA_STATE_ERROR);
    assert(mGcgba_Read(buffer, sizeof(buffer), GBA2_EAPPLI_TYPE_NEEDLEWORK) == GBA2_GBA_STATE_ERROR);
    assert(mGcgba_CheckRecv(buffer, sizeof(buffer)) == GBA2_GBA_STATE_ERROR);
    assert(mGcgba_Send(buffer, sizeof(buffer)) == GBA2_GBA_STATE_ERROR);
    assert(mGcgba_SendGame(buffer, sizeof(buffer), 0) == GBA2_GBA_STATE_ERROR);
    assert(mGcgba_send_eAppri(buffer, sizeof(buffer)) == GBA2_EAPPLI_FAILURE_NO_GBA);
    for (i = 0; i < sizeof(buffer); ++i) assert(buffer[i] == 0xA5);
    mGcgba_InitVar();
    assert(mGcgba_ConnectEnabled() == GBA2_GBA_STATE_TRANSMITTING);
    mGcgba_EndComm();
    mGcgba_Finish();
    assert(Port == -1);
    puts("e+ GBA link times out as disconnected; transfers fail without changing buffers");
    return 0;
}

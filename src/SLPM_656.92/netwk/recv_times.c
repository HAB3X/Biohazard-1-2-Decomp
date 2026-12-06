/* NETWK.BIN, File 2: two time limits received from the lobby server. */
#include "common.h"
#include "mh1/types.h"

extern u8 D_0064C4E8[];
extern s8 D_0064C69C[];
extern s32 D_0024955C;              /* the first limit, in frames (30 a second) */
extern f32 D_00249558;              /* the second limit, in minutes */
extern u8 recv_work[];

u8 *GetRecvData32(u32 *, u8 *);

/* While D_0064C4E8 is set and D_0064C69C clear, reads two times in sixtieths from the reply; zero leaves a limit
   as it was. */
void func_005577B0(void) {
    u32 frames = 0;
    u32 sixtieths = 0;

    if (D_0064C4E8[0] != 0 && D_0064C69C[0] == 0) {
        GetRecvData32(&sixtieths, GetRecvData32(&frames, recv_work));
        if (frames != 0) {
            D_0024955C = frames / 60 * 30;
        }
        if (sixtieths != 0) {
            D_00249558 = sixtieths / 60;
        }
    }
}

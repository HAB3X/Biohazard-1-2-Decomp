/* NETWK.BIN, File 2: lobby request callbacks of its room screen (screen 0xE). */
#include "common.h"
#include "mh1/types.h"
#include "netwk_front.h"

extern s8 D_0062E230[], D_0062E23E[], D_0062E23F[], D_0062E240[], D_0062E241[];
extern u8 D_0062E65B[], D_0062DCC0[], D_00630BD4[];
extern NetPlazaInfo PlazaInfo[];
typedef struct { u16 unk0; u8 unk2[0x15A]; } NetPlazaMark;
extern NetPlazaMark D_006294A6[];
void *memset(void *, int, unsigned int);
void request_modal_close_by_id_or_all_marker(s32);
void reset_to_frontend_mode_eleven_with_connection_dependent_subphase(NetFrontWork *);
void func_0055BA20(u16, char *, char *, u8 *);
void func_0055A700(u16, u8 *);

/* Request 5's answer: on success moves to the next screen part, else leaves for screen 11. */
void func_005D1B80(NetResult res) {
    if (D_0062E230[0] != 6 && D_0062E65B[0] == 5) {
        D_0062E65B[0] = 0;
        if (res.val == 0) {
            D_0062E23F[0] = 0;
            D_0062E240[0] = 0;
            D_0062E23E[0]++;
        } else {
            request_modal_close_by_id_or_all_marker(0x4C);
            reset_to_frontend_mode_eleven_with_connection_dependent_subphase((NetFrontWork *)D_0062E230);
        }
    }
}

/* The room member list's answer: clears the four rooms, then fills them. */
void func_005D3530(NetResult res) {
    s32 i;

    if (D_0062E230[0] != 6 && D_0062E230[0] == 0xE) {
        D_0062E240[0]++;
        memset(D_00630BD4, 0, 0xEA0);
        if (res.val == 0) {
            for (i = 0; i < 4; i++) {
                u8 *r = (u8 *)D_0062E230 + i * 0x3A8;

                func_0055BA20(i, (char *)r + 0x2E6C, (char *)r + 0x2E74, r + 0x2E88);
            }
        }
    }
}

/* The lobby name's answer: reads the chosen lobby's counts, or clears its mark. */
void func_005D35E0(NetResult res) {
    if (D_0062E230[0] != 6 && D_0062E230[0] == 0xE) {
        s32 n;

        D_0062E240[0]++;
        n = D_0062DCC0[0];
        if (res.val == 0) {
            func_0055A700(n, (u8 *)&PlazaInfo[n - 1].unk2);
        } else {
            D_006294A6[n].unk0 = 0;
        }
    }
}

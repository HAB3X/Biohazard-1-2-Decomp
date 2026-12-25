// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* BOTH GAMES | libraries > sony > libcdvd > text_00260000_s8_w4.c */
/* From Kingdom Hearts' decomp (ShayVD/kh1-decomp, MIT; its licence is in LICENSE beside this file): src/sdk/gcc991111/text_00260000_s8_w4.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here. Its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#define func_002698c8 cdvd_exit
#define func_00269a18 PowerOffCB
#include "sdk/common_7.h"

s32 sceSifCallRpc(void *, u32, u32, void *, s32, void *, s32, void *, void *);

void scePrintf(const char *fmt, ...);

void sceSifInitRpc(s32 mode);

s32 sceSifBindRpc(void *client, u32 rpc, s32 mode);

s32 sceSifCallRpc(void *client, u32 fno, u32 mode, void *send, s32 ssize, void *recv, s32 rsize, void *end_func, void *end_para);

s32 GetThreadId(void);

void sceSifWriteBackDCache(void *addr, s32 size);

void cmd_sem_init(void);

void func_002698c8(void);

void func_00269a18(void);

s32 sceCdSyncS(s32 mode);

#define VS(x) (*(volatile s32 *)&(x))
#define UNC(x) (*(s32 *)((u32)&(x) | 0x20000000))

typedef struct { u8 pad[0x24]; void *server; } SifClient;

extern s32 SCE_CD_debug, cb_semid, Init_seq, _sceCd_ncmd_semid, _sceCd_scmd_semid, _sceCd_ee_read_mode, _ncmd_bind, _icmd_bind, _sf_bind, _scmd_dr_bind, _scmd_bind, _it_bind, D_001E9ED4;

extern s32 my_thid;

extern u8 cdit[];

extern s32 _i_mode;

extern s32 _sceCd_scmdrdata[];

extern char D_00219238[], D_00219258[];

/* Starts the disc library, or shuts it down. The game calls it once at start-up, before any other disc function.
   In: `mode`, 0 to start and wait for the drive, 1 to start without waiting, 5 to shut down. Out: 1 when it worked; 2
   when the drive's software is an old version; 0 when the drive was busy or did not answer.
   Name: Sony's, from Kingdom Hearts' decomp.
   Games: Both games.
   Versions: Japanese. */
// src: KH1 src/sdk/gcc991111/text_00260000_s8_w4.c sceCdInit
s32 sceCdInit(s32 mode)  {
    s32 r, b, j;
    s32 v3, v1, v2;
    s32 *res;
    /* Step 1. Refuse while a short command is still running. */
    if (sceCdSyncS(1)) return 0;
    /* Step 2. Start the request link, remember which job is starting the library, and mark every connection to the
       drive's services as not made yet. */
    sceSifInitRpc(0);
    j = GetThreadId();

    VS(Init_seq) = 1;
    my_thid = j;
    _sf_bind = -1;
    _ncmd_bind = -1;
    _scmd_bind = -1;
    _scmd_dr_bind = -1;
    VS(_it_bind) = -1;
    _icmd_bind = -1;
    _sceCd_ee_read_mode = 0;
    D_001E9ED4++;

    /* Step 3. Connect to the drive's start-up service, asking again after a short pause until it is up. Then send the
       mode and wait. */
    while (1) {
        if ((b = sceSifBindRpc(cdit, 0x80000592, 0)) < 0) {
            if (SCE_CD_debug > 0) scePrintf(D_00219238, b, D_001E9ED4);
            j = 0x100000;
            while (--j != -1);
            continue;
        }
        if (((SifClient *)cdit)->server) {
            _i_mode = mode;
            _it_bind = 0;
            sceSifWriteBackDCache(&_i_mode, 4);
            res = _sceCd_scmdrdata;
            if (sceSifCallRpc(cdit, 0, 0, &_i_mode, 4, res, 16, 0, 0) < 0) {
                VS(Init_seq) = 0;
                return 0;
            }
            break;
        }
        j = 0x100000;
        while (--j != -1);
    }
    /* Step 4. Read the versions the drive reported. A third value of 254 turns on debug messages (shown only on a
       developer's screen); versions below 2 give the answer 2. */
    r = 1;
    v1 = UNC(res[1]);
    v2 = UNC(res[2]);
    v3 = UNC(res[3]);
    if (v3 != 255) {
        if (v3 == 254) SCE_CD_debug = 1;
        else if (v1 / 256 < 2 || v2 / 256 < 2) r = 2;
    }
    VS(Init_seq) = 0;
    /* Step 5. Shutting down (mode 5): run the library's shut-down routine and forget its locks. */
    switch (mode) {
    case 0:
    case 1:
        break;
    case 5:
        if (SCE_CD_debug > 0) scePrintf(D_00219258);
        func_002698c8();
        VS(_sceCd_ncmd_semid) = -1;
        VS(_sceCd_scmd_semid) = -1;
        VS(cb_semid) = -1;
        goto out;
    }
    /* Step 6. Starting: run the library's two set-up routines. */
    cmd_sem_init();
    func_00269a18();
out:
    return r;
}

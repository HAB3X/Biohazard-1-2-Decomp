// cc: ee-gcc2.96 -O2 -G0 -g2
/* FILE 2 ONLY | libraries > cri > system > srd_exec_hst_f2.c */
/* CRI SRD sector reads: the step of a read from the host PC.
   From a matched decomp.me scratch (decomp.me/scratch/gP4sD).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

typedef char s8;
typedef int s32;
typedef long long s64;
typedef signed int Sint32;
typedef signed long Sint64;

typedef struct {
    /* 0x00 */ s8 unk0;
    /* 0x01 */ s8 unk1;
    /* 0x02 */ s8 unk2;
    /* 0x03 */ char pad3[1];
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ void* unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ void* unk18;
    /* 0x1C */ char pad1C[4];
    /* 0x20 */ s32 unk20;
    /* 0x24 */ char pad24[4];
    /* 0x28 */ s64 unk28;
    /* 0x30 */ s32 fd;
    /* 0x34 */ s32 unk34;
} SRD_OBJ;

typedef SRD_OBJ *SRD;

extern s32 volatile srd_debug_rdbg_cnt;
extern s32 volatile srd_debug_rded_cnt;

void SRD_SetHistory(Sint32 arg0);
Sint32 SRD_SceRead(Sint32 fd, void *buf, Sint32 nbyte);
Sint32 SRD_SceIoctl(Sint32 fd, Sint32 req, void *arg2);
void srd_wait_hst(SRD srd);
Sint64 SRD_SceLseek(Sint32 fd, Sint64 offset, Sint32 whence);

/* Does one round of work on a read from a file on the developer's computer. This copy is written with switch
   statements; the steps are the same as in the other copy. In: `srd`, the request record.
   Games: File 2 only.
   Versions: Japanese. */
// src: DECOMPME gP4sD.c srd_exec_hst
void srd_exec_hst(SRD srd) {
    s32 executing;
    s64 offset;

    /* Step 1. Asked to give up: a read in flight is waited out; any other request is simply dropped. */
    if (srd->unk4 == 1) {
        switch (srd->unk2) {
        case 0:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            break;

        case 2:
            srd_wait_hst(srd);
            srd->unk2 = 0;
            srd_debug_rded_cnt += 1;
            /* fallthrough */

        case 1:
        case 3:
        case 9:
            srd->unk2 = 0;
            break;
        }

        srd->unk4 = 0;
    }

    /* Step 2. A request waiting to start: move to the place in the file (blocks of 2,048 bytes) and start the read. */
    switch (srd->unk2) {
    case 1:
        SRD_SetHistory(0x2000);
        offset = SRD_SceLseek(srd->fd, (srd->unk28 << 11), 0);
        SRD_SetHistory(0x2001);

        if (offset < 0) {
            srd->unk2 = 9;
            srd->unk34 = offset;
        }

        SRD_SetHistory(0x2100);
        offset = SRD_SceRead(srd->fd, srd->unk18, srd->unk20);
        SRD_SetHistory(0x2101);

        if (offset >= 0) {
            srd->unk2 = 2;
            srd_debug_rdbg_cnt += 1;
        } else {
            srd->unk2 = 9;
            srd->unk34 = offset;
        }

        break;
    }

    /* Step 3. A read in flight: ask the file's device whether it has finished, and mark the request done or failed. */
    switch (srd->unk2) {
    case 2:
        SRD_SetHistory(0x2200);

        if (SRD_SceIoctl(srd->fd, 1, &executing) < 0) {
            SRD_SetHistory(0x2201);
            srd->unk2 = 9;
            srd->unk34 = -1;
        } else {
            SRD_SetHistory(0x2202);

            if (executing == 0) {
                srd->unk2 = 3;
                srd_debug_rded_cnt += 1;
            }
        }

        break;
    }
}

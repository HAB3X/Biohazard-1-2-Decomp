// cc: ee-gcc2.96 -O2 -G0 -g2
/* FILE 2 ONLY | libraries > cri > files > func_00139390_f2.c */
/* CRI DVCI disc files: the step of an open file.
   From a matched decomp.me scratch (decomp.me/scratch/w9xhE).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define SRD_GetStat srd_get_request_state_signed_byte
#define dvCiExecHndl dvci_update_handle_from_request_state
#define NULL 0

typedef char s8;
typedef int s32;
typedef signed int Sint32;
typedef void* SRD;

typedef struct {
    /* 0x00 */ s8 used;
    /* 0x01 */ char pad1[1];
    /* 0x02 */ s8 stat;
    /* 0x03 */ char pad3[9];
    /* 0x0C */ s32 pos;
    /* 0x10 */ s32 reqsct;
    /* 0x14 */ s32 rdsct;
    /* 0x18 */ char pad18[4];
    /* 0x1C */ SRD srd;
    /* 0x20 */ char pad20[0x28];
} DVG_CI_OBJ;

typedef DVG_CI_OBJ *DVG_CI;

void SRD_Destroy(SRD srd);
Sint32 SRD_GetStat(SRD srd);
void SVM_LockVar();
void SVM_UnlockVar();

/* Does one pass of work for an open file on the game disc: looks at how its read is getting on and updates the file's
   state (0 idle, 1 read finished, 3 read failed). In: `dvg_ci`, the file. The disc device's server (dvCiExecServer)
   runs it for each open file each time it runs.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DECOMPME w9xhE.c dvCiExecHndl
void dvCiExecHndl(DVG_CI dvg_ci) {
    if (dvg_ci->srd == NULL) {
        return;
    }

    SVM_LockVar();

    switch (SRD_GetStat(dvg_ci->srd)) {
    /* Still reading (the disc reader's states 1, 2 and 4 to 8): nothing changes yet. */
    case 1:
    case 2:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        break;

    /* The read failed: the file is marked failed and the read request given back. */
    case 9:
        dvg_ci->stat = 3;
        SRD_Destroy(dvg_ci->srd);
        dvg_ci->srd = NULL;
        break;

    /* The read finished: the blocks count as read, the position moves on, and the request is given back. */
    case 3:
        dvg_ci->rdsct = dvg_ci->reqsct;
        dvg_ci->stat = 1;
        dvg_ci->pos += dvg_ci->reqsct;
        SRD_Destroy(dvg_ci->srd);
        dvg_ci->srd = NULL;
        break;

    /* The read was dropped: the file is idle again. */
    case 0:
        dvg_ci->stat = 0;
        SRD_Destroy(dvg_ci->srd);
        dvg_ci->srd = NULL;
        break;
    }

    SVM_UnlockVar();
}

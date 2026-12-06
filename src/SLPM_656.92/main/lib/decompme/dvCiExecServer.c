// cc: ee-gcc2.96 -O2 -G0 -g2
/* From a matched decomp.me scratch (decomp.me/scratch/Uip4u): Uip4u.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define dvCiExecHndl dvci_update_handle_from_request_state

typedef int s32;

typedef char Sint8;

typedef signed int Sint32;

extern ;

#define DVG_CI_MAX_OBJ 40

typedef struct {
    // total size: 0x48
    Sint8 used;
    char pad1[0x47];
} DVG_CI_OBJ;

typedef DVG_CI_OBJ* DVG_CI;

s32 SVM_TestAndSet(s32*);

void dvCiExecHndl(DVG_CI);

extern s32 dvci_execserver_enter_flg;

extern DVG_CI_OBJ dvg_ci_obj[DVG_CI_MAX_OBJ];

// src: DECOMPME Uip4u.c dvCiExecServer
void dvCiExecServer()  {
    DVG_CI dvg_ci;
    Sint32 i;

    if (SVM_TestAndSet(&dvci_execserver_enter_flg) == 0) {
        return;
    }

    for (i = 0; i < DVG_CI_MAX_OBJ; i++) {
        dvg_ci = &dvg_ci_obj[i];

        if (dvg_ci->used == 1) {
            dvCiExecHndl(dvg_ci);
        }
    }
    
    dvci_execserver_enter_flg = 0;
}

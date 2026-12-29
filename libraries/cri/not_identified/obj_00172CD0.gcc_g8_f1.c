// cc: ee-gcc2.96 -O2 -G8
/* FILE 1 ONLY | libraries > cri > not identified > obj_00172CD0.gcc_g8_f1.c */
/* CRI Sofdec player: how it keeps its frames in step.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/sofdec/obj_00172CD0.gcc_g8.c.
   The words these comments use are explained in libraries/README.md. */

extern char E2010801_mwPlyGetFrmSync_inv_hn[];      /* "E2010801: mwPlyGetFrmSync: handle is invalid." */

int MWSFD_GetFrmSync(int ply);
int MWSFD_IsEnableHndl(int ply);
void MWSFSVM_Error(char *msg);

/* Gives a movie player's "hand out late pictures too" switch (MWSFD_GetFrmSync; mwPlySetFrmSync sets it, and it starts
   at 0). A record that is not a valid player is reported as an error and gives 0. Nothing in the game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: DMC3 src/lib/cri/sofdec/obj_00172CD0.gcc_g8.c func_00172D50 (the same bytes as this function, under the donor's name)
int mwPlyGetFrmSync(int ply) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(E2010801_mwPlyGetFrmSync_inv_hn);
        return 0;
    }
    return MWSFD_GetFrmSync(ply);
}

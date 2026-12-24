// cc: ee-gcc2.96 -O2 -G8
/* FILE 1 ONLY | libraries > cri > not identified > obj_00172CD0.gcc_g8_f1.c */
/* CRI Sofdec player: how it keeps its frames in step.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/sofdec/obj_00172CD0.gcc_g8.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
#define func_00172D50 mwPlyGetFrmSync
#define func_00172DA0 MWSFD_GetFrmSync
#define func_00175E88 MWSFD_IsEnableHndl
#define func_001798E8 MWSFSVM_Error

extern char D_002208A0[];      /* "E2010801: mwPlyGetFrmSync: handle is invalid." */

int func_00172DA0(int ply);
int func_00175E88(int ply);
void func_001798E8(char *msg);

/* Gives how a movie player keeps its pictures in time. A record that is not a valid player is reported as an error and
   gives 0.
   Games: File 1 only.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/sofdec/obj_00172CD0.gcc_g8.c func_00172D50
int func_00172D50(int ply) {
    if (func_00175E88(ply) == 0) {
        func_001798E8(D_002208A0);
        return 0;
    }
    return func_00172DA0(ply);
}

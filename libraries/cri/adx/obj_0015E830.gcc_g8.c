// cc: ee-gcc2.96 -O2 -G8
/* BOTH GAMES | libraries > cri > adx > obj_0015E830.gcc_g8.c */
/* CRI PS2RNA: clearing the sound buffer.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/sj/obj_0015E830.gcc_g8.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define D_005945D8 D_0021F4C8
#define func_0015E818 scePrintf

extern char D_005945D8[];      /* "PS2RNA_ClearBuf: not implemented\n" */

int func_0015E818(const char *fmt, ...);
void MWSFLIB_SetErrCode() __asm__("PS2RNA_ClearBuf");

/* A stand-in for a missing function: only prints, for developers, that it is not there.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/sj/obj_0015E830.gcc_g8.c MWSFLIB_SetErrCode
void MWSFLIB_SetErrCode() {
    func_0015E818(D_005945D8);
}

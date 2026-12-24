// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > sony > not identified > obj_0012A0F0.gcc.c */
/* C library (newlib): flushing line-buffered files, the reentrant sbrk, and fopen.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_0012A0F0.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define D_0026DDC4 _impure_ptr
#define D_01DFC7EC errno
#define func_0010E3E0 sbrk
#define func_001265F0 fflush
#define func_0012A6F0 lflush
#define func_0012A8A8 _sbrk_r
#define func_0012A970 Newlib_FopenR
#define func_0012AB80 fopen

extern int D_01DFC7EC;
extern void *D_0026DDC4;       /* the program's reent structure */

int func_001265F0(void *fp);
int func_0010E3E0(int incr);
void *func_0012A970(void *reent, const char *name, const char *mode);

/* Writes out the text a file is holding, if the file is open for writing and set to send whole lines. The C library
   runs it over every such file before reading from the keyboard. In: `fp`, the file. Out: the result, or 0 when the
   file is not of that kind.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_0012A0F0.gcc.c func_0012A6F0
int func_0012A6F0(char *fp) {
    if ((*(unsigned short *)(fp + 12) & 9) == 9) {
        return func_001265F0(fp);
    }
    return 0;
}

/* Grows the C library's memory pool and stores the system's error number if it failed. The body is newlib's _sbrk_r.
   In: `reent`, the library's state; `incr`, how many bytes. Out: where the new part starts, or -1.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_0012A0F0.gcc.c func_0012A8A8
int func_0012A8A8(int *reent, int incr) {
    int ret;

    D_01DFC7EC = 0;
    ret = func_0010E3E0(incr);
    if (ret == -1 && D_01DFC7EC != 0) {
        *reent = D_01DFC7EC;
    }
    return ret;
}

/* Opens a file for the C library's file functions. The body is the C library's fopen. In: `name`; `mode`, such as "r"
   or "w". Out: the file, or 0.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_0012A0F0.gcc.c func_0012AB80
void *func_0012AB80(const char *name, const char *mode) {
    return func_0012A970(D_0026DDC4, name, mode);
}

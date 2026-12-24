// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* BOTH GAMES | libraries > sony > libmpeg > func_0010B488.c */
/* From Syphon Filter: The Omega Strain's decomp (zm2283145/syphon-filter-omega-strain-decomp, used with the author's permission): src/lib/libmpeg/func_0010B488.c.
   The functions below compile to the same bytes as Outbreak's. Everything else of the file is a declaration
   here, and its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
typedef struct { int (*func)(void *, int *, void *); void *arg; void *gp; } CbB488;
typedef struct { int f0; int f4; int f8; CbB488 cb[1]; } CbTblB488;
typedef struct { char pad[0x40]; CbTblB488 *tbl; } ObjB488;

/* Switches the data base register ($gp: the value code uses to find its own data, see libraries/README.md) to a given
   value and returns the old one. Needed around a call from the library into the game's code. It is written in
   assembly (the processor's own instructions), because the C language has no way to change that register.
   Games: Both games.
   Versions: Japanese. */
static __inline__ void *ChangeGP_B488(void *gp) {
    void *old;
    /* Copy $gp out, then put the new value in. */
    __asm__ volatile("move %0, $gp\n\tmove $gp, %1" : "=&r"(old) : "r"(gp) : "memory");
    return old;
}

/* Puts the data base register ($gp) back to a saved value. Written in assembly for the same reason as
   ChangeGP_B488 (B488 in both names is the file's address, 0x0010B488).
   Games: Both games.
   Versions: Japanese. */
static __inline__ void SetGP_B488(void *gp) {
    /* Put the saved value back in $gp. */
    __asm__ volatile("move $gp, %0" : : "r"(gp) : "memory");
}
// src: SYPHON src/lib/libmpeg/func_0010B488.c _dispatchMpegCallback
int _dispatchMpegCallback(ObjB488 *o, int *id) __asm__("_sceMpegDispatchMpegCallback");

/* Calls the function the game gave the library (with sceMpegAddCallback) for one kind of movie event: out of data, a
   picture is ready, an error and so on. In: `o`, the movie; `id`, the event. Out: what the game's function returned; 0
   when none is registered.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libmpeg/func_0010B488.c _dispatchMpegCallback
int _dispatchMpegCallback(ObjB488 *o, int *id) {
    int r = 0;
    if (o != 0) {
        CbTblB488 *t = o->tbl;
        if (t != 0) {
            /* Look the function up by the event's number. If there is one, call it with the game's own $gp value in
               place (saved by sceMpegAddCallback), so the game's function finds its data. */
            int (*f)(void *, int *, void *) = t->cb[*id].func;
            if (f != 0) {
                void *save = ChangeGP_B488(t->cb[*id].gp);
                r = f(o, id, t->cb[*id].arg);
                SetGP_B488(save);
            }
        }
    }
    return r;
}

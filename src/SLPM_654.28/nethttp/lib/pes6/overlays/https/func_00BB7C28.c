// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB7C28.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_00C3DAC8 names_cmp
#define D_00C3DACC names_hash
#define D_00CC9628 free_type
#define func_00BB6148 lh_free
#define func_00BB63D0 lh_doall
#define func_00BB7BF8 names_lh_free
#define func_00BB7C28 OBJ_NAME_cleanup
#define func_00BDA038 sk_free

typedef struct lhash_st {
    unsigned char reserved_00[40];
    unsigned long down_load;
    unsigned char reserved_30[120];
} LHASH;
extern void func_00BB6148(LHASH *lh);
extern void func_00BB63D0(LHASH *lh, void (*func)());
typedef struct stack_st STACK;
extern void func_00BDA038(STACK *);
typedef struct obj_name_st OBJ_NAME;
extern LHASH *D_00716FC0;
extern STACK *D_00C3DAC8;
extern STACK *D_00C3DACC;
extern STACK *D_00716FD0;
extern int D_00CC9628;
extern void func_00BB7BF8(OBJ_NAME *onp, int type);


// src: PES6 src/overlays/https/func_00BB7C28.c func_00BB7C28
void func_00BB7C28(int type) {
    unsigned long down_load;
    if (D_00716FC0 == ((void *)0))
        return;
    D_00CC9628 = type;
    down_load = D_00716FC0->down_load;
    D_00716FC0->down_load = 0;
    func_00BB63D0(D_00716FC0, func_00BB7BF8);
    if (type < 0) {
        func_00BB6148(D_00716FC0);
        func_00BDA038(D_00C3DACC);
        func_00BDA038(D_00C3DAC8);
        func_00BDA038(D_00716FD0);
        D_00716FC0 = (void *)0;
        D_00C3DACC = (void *)0;
        D_00C3DAC8 = (void *)0;
        D_00716FD0 = (void *)0;
    } else
        D_00716FC0->down_load = down_load;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* BOTH GAMES | libraries > sony > libdev > sceDevVu1PutCnd.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/sdk/libdev/sceDevVu1PutCnd.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data.
   Words used here: a vector unit (VU0, VU1) is one of two small maths processors beside the main one; a VIF is the
   unit in front of each that unpacks the data sent to it; its line of waiting data (FIFO) holds 16-byte pieces.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#define sceDevVu1PutCnd func_00102760
#define sceVu0MemWriteQ func_00102380
#define sceVuCheckBusy func_00102350

typedef unsigned int u_int;

typedef unsigned short u_short;

typedef unsigned long u_long;

typedef unsigned int u_long128 __attribute__((mode(TI)));

typedef struct {
    u_long128 vf[32];
    u_int status;
    u_int mac;
    u_int clipping;
    u_int r;
    u_int i;
    u_int q;
    u_int p;
    u_short vi[16];
} sceDevVu1Cnd;

typedef union {
    u_long128 qword;
    u_long dword[2];
    u_int word[4];
} Vu1RegData;

int sceVuCheckBusy(void);

void sceVu0MemWriteQ(u_short addr, void *data);

/* Where VU1's registers show up in VU0's memory, in 16-byte places. */
#define VU1_VF_ADDR       0x400 /* VU1 VF00..VF31 */
#define VU1_VI_ADDR       0x420 /* VU1 VI00..VI15 */
#define VU1_STATUS_ADDR   0x430
#define VU1_MAC_ADDR      0x431
#define VU1_CLIPPING_ADDR 0x432
#define VU1_R_ADDR        0x434
#define VU1_I_ADDR        0x435
#define VU1_Q_ADDR        0x436
#define VU1_P_ADDR        0x437

/* Puts back what sceDevVu1GetCnd saved, so VU1 is exactly as it was. VU1 is the second of the console's two small maths
   processors (vector units); it works out what is drawn. A debugging aid from Sony's library: no code in the game calls
   it. In: `cnd`, the saved values. Out: 1 when done, 0 when a vector unit is busy.
   Name: Sony's, from Pro Evolution Soccer 6's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: PES6 src/sdk/libdev/sceDevVu1PutCnd.c sceDevVu1PutCnd
int sceDevVu1PutCnd(sceDevVu1Cnd *cnd)  {
    Vu1RegData data;
    u_int i;

    /* Step 1. Only while both vector units are idle. */
    if (sceVuCheckBusy()) {
        return 0;
    }
    /* Step 2. Its 32 vector slots (registers): the places VU1 keeps the numbers it is working on, each four numbers
       with a fraction part. */
    for (i = 0; i < 32; i++) {
        data.qword = cnd->vf[i];
        sceVu0MemWriteQ(VU1_VF_ADDR + i, &data);
    }
    /* Step 3. Its seven single values: the status marks (what its last sums found), the result marks of its last sum
       ("mac"), the clipping marks (which corners of a shape fell outside the edges of the view), the random number (r),
       and the results of its three special sums: I (a fixed number given with a step), Q (a division or square root)
       and P (a longer sum, such as a sine). */
    data.qword = 0;     /* the unused parts of each 16-byte write are 0 */
    data.dword[0] = cnd->status;
    sceVu0MemWriteQ(VU1_STATUS_ADDR, &data);
    data.dword[0] = cnd->mac;
    sceVu0MemWriteQ(VU1_MAC_ADDR, &data);
    data.dword[0] = cnd->clipping;
    sceVu0MemWriteQ(VU1_CLIPPING_ADDR, &data);
    data.dword[0] = cnd->r;
    sceVu0MemWriteQ(VU1_R_ADDR, &data);
    data.dword[0] = cnd->i;
    sceVu0MemWriteQ(VU1_I_ADDR, &data);
    data.dword[0] = cnd->q;
    sceVu0MemWriteQ(VU1_Q_ADDR, &data);
    data.dword[0] = cnd->p;
    sceVu0MemWriteQ(VU1_P_ADDR, &data);
    /* Step 4. Its 16 whole-number slots (no fraction part), used for counts and places in its memory. */
    for (i = 0; i < 16; i++) {
        data.dword[0] = cnd->vi[i];
        sceVu0MemWriteQ(VU1_VI_ADDR + i, &data);
    }
    return 1;
}

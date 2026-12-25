// cc: ee-gcc2.96 -O1 -G0
/* FILE 2 ONLY | libraries > cri > not identified > obj_0015ACA0.gcc_o1_4_f2.c */
/* File 2's memory card library (libmc2): writing a cluster through the cache.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/cvfs/obj_0015ACA0.gcc_o1.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

int func_00186EB8(int port, char *buf, int cluster);

/* Queues one block to be written to a memory card's file area, by passing straight on to func_00186EB8. In: `port`,
   the slot; `buf`; `cluster`, the block.
   Games: File 2 only.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/cvfs/obj_0015ACA0.gcc_o1.c func_0015ACD0 (the same bytes as this function, under the donor's name)
int func_001873B0(int port, char *buf, int cluster) {
    int result;
    result = func_00186EB8(port, buf, cluster);
    return result;
}

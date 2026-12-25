// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_00188F90.gcc.c */
/* CRI Sofdec on the PS2 (SFMPVP): putting video data into the IPU's ring buffer.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/misc/obj_00188F90.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

typedef struct SfdIpuStream SfdIpuStream;

#define UNCACHED(addr) ((char *)(((int)(addr) & 0xfffffff) | 0x20000000))

void viBufBeginPut(SfdIpuStream *stream, char **first, int *firstSize, char **second, int *secondSize);
void viBufEndPut(SfdIpuStream *stream, int bytes);
int copy2area(char *buf, int size, char *dst, int cap, char *src, int len, char *data, int dataLen);

/* Copies bytes of movie data into the free part of the ring area that feeds the console's picture chip (the IPU),
   writing straight to memory: the processor keeps a small fast copy of recently used memory (its cache), and writing
   around it makes sure the chip, which reads memory itself, sees the new bytes. Runs while a movie plays, each time the
   decoder passes the chip more picture data (SFMPVP_Put, sfmpvps2_ExecIpu). In: `stream`, the ring; `src`, `len`. Out:
   `len` when copied, 0 when it does not fit.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/misc/obj_00188F90.gcc.c func_00188FF8 (the same bytes as this function, under the donor's name)
int sfmpvp_PutVibuf(SfdIpuStream *stream, char *src, int len) {
    char *first;
    int firstSize;
    char *second;
    int secondSize;
    int bytes;

    viBufBeginPut(stream, &first, &firstSize, &second, &secondSize);
    bytes = copy2area(UNCACHED(first), firstSize, UNCACHED(second), secondSize, src, len, 0, 0);
    viBufEndPut(stream, bytes);
    return bytes;
}

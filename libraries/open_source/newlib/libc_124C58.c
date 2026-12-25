// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > open source > newlib > libc_124C58.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libc/libc_124C58.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
extern struct siov_00124C58 { const void* iov_base; unsigned int iov_len; };
extern struct suio_00124C58 { struct siov_00124C58* uio_iov; int uio_iovcnt; int uio_resid; };
extern int __sfvwrite(void* fp, struct suio_00124C58* uio);

/* Writes a number of items of a given size from memory to a file (the C library's fwrite). In: `buf`, the data;
   `size`, `count`; `fp`, the file. Out: how many whole items were written. It hands the bytes to the library's
   writer (__sfvwrite) as a one-piece list: `iov` says where the bytes are and how many, `uio` holds the list.
   Name: from Syphon Filter's decomp; the C library's name is fwrite. The online code's security library (SSL) writes
   its files with it (file_write).
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libc/libc_124C58.c Libc_Fwrite
unsigned int Libc_Fwrite(const void* buf, unsigned int size, unsigned int count, void* fp) {
  unsigned int n;
  struct suio_00124C58 uio;
  struct siov_00124C58 iov;

  iov.iov_base = buf;
  uio.uio_resid = iov.iov_len = n = count * size;
  uio.uio_iov = &iov;
  uio.uio_iovcnt = 1;

  if (__sfvwrite(fp, &uio) == 0)
    return count;
  return (n - uio.uio_resid) / size;
}

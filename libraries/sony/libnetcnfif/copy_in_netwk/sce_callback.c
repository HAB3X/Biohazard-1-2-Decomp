// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libnetcnfif > copy in netwk > sce_callback.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_0027D078.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
/* The three steps sce_create_callback_thread copied in (the words after the first of gcallback): open, read, close. */
extern int (*gcallback_open)(void *, void *, int, int, int *);
extern int (*gcallback_read)(int, void *, void *, int *, int, int);
extern int (*gcallback_close)(int);

/* Gives the place in memory `off` bytes on from `base`. sce_callback uses it to find the names inside a request.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static inline void *offset(void *base,int off) { return (char*)base+off; }

/* Calls the registered "open" step (my_open), if there is one; otherwise gives -1. The step's last input is the
   request's second word (e + 1), where the open step reports the file's size.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static inline int callC(void *a, void *b, int c, int d, int *e) {
    if (gcallback_open) return gcallback_open(a, b, c, d, e + 1);
    return -1;
}

/* Calls the registered "read" step (my_read), if there is one; otherwise gives -1. The fourth input is moved on one
   word (d + 1), past the word the answer goes in.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static inline int callD(int a, void *b, void *c, int *d, int e, int f) {
    if (gcallback_read) return gcallback_read(a, b, c, d + 1, e, f);
    return -1;
}

/* Calls the registered "close" step (my_close), if there is one; otherwise gives -1.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static inline int callE(int a) {
    if (gcallback_close) return gcallback_close(a);
    return -1;
}

/* Handles a request from the network settings driver to open, read or close a memory card file. In: `fno`, which of
   the three; `buf`, the request, which is also where the answer goes. Out: `buf`, with the step's result in its first
   number.
   No C code calls it by name: the card service job runs it for each request the driver sends.
   Name: from Monster Hunter's symbol table.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: SYPHON src/lib/func_0027D078.c sce_callback
int *sce_callback(unsigned int fno, int *buf) {
    int r = -1;
    /* Request 12 is open, 13 is read, 14 is close. Each takes its values out of the request and calls the registered
       step. An open request holds two option numbers, the device name's length, then (16 bytes in) the device name
       followed by the file name; the file's size comes back as its second number. A read request holds the file's
       number, the first name's length, where in the file to start, how many bytes, then (20 bytes in) the names;
       the bytes read come back from its second number on. A close request holds the file's number. */
    switch (fno) {
    case 0xC:
        r = callC((char *)buf + 0x10, offset(buf,buf[2]+0x10), buf[0], buf[1], buf);
        break;
    case 0xD:
        r = callD(buf[0], (char *)buf + 0x14, offset(buf,buf[1]+0x14), buf, buf[3], buf[4]);
        break;
    case 0xE:
        r = callE(buf[0]);
        break;
    }
    buf[0] = r;
    return buf;
}


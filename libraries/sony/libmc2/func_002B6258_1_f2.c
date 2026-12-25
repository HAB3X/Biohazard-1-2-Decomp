// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libmc2 > func_002B6258_1_f2.c */
/* From Syphon Filter: The Omega Strain's decomp (zm2283145/syphon-filter-omega-strain-decomp, used with the author's
   permission): src/lib/func_002B6258.c, its sceMc2Chmod, once for each of libmc2's other synchronous calls: each
   starts its ...Async call and waits for it. Outbreak's ...Async calls take a plain int third argument (the
   donor's takes an unsigned short, which would add a 16-bit mask); everything else is the donor's.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

#define sceMc2Sync2 func_00181D30

extern void sceMc2Sync2(int a, int b, int *result);

extern int sceMc2GetInfoAsync(int a, int b, int c, int d);
extern int sceMc2FormatAsync(int a, int b, int c, int d);
extern int sceMc2UnformatAsync(int a, int b, int c, int d);
extern int sceMc2ReadFileAsync(int a, int b, int c, int d);
extern int sceMc2WriteFileAsync(int a, int b, int c, int d);
extern int sceMc2CreateFileAsync(int a, int b, int c, int d);
extern int sceMc2DeleteAsync(int a, int b, int c, int d);
extern int func_00181910(int a, int b, int c, int d);
extern int sceMc2MkdirAsync(int a, int b, int c, int d);
extern int func_00181710(int a, int b, int c, int d);
extern int sceMc2GetDirAsync(int a, int b, int c, int d);

/* Asks a memory card about itself (is one in, its kind, formatted or not, free room) and waits for the answer. Out: 0,
   or an error code.
   The network settings driver's card reader (my_open) calls it when it looks at a memory card.
   Name: Sony's, from Viewtiful Joe's symbol list (by File 1's copy).
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B6258.c sceMc2Chmod (the shape donor: this wrapper copies its form, start then wait)
int sceMc2GetInfo(int a, int b, int c, int d)  {
    /* Start the job; if it started, wait for its result. */
    int r = sceMc2GetInfoAsync(a, b, c, d);
    if (r != 0)
        return r;
    sceMc2Sync2(0, 0, &r);
    return r;
}

/* Formats a memory card and waits until it is done. File 2's copy of sceMc2Format. Out: 0, or an error code.
   No code in File 2 calls it.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B6258.c sceMc2Chmod (the shape donor: this wrapper copies its form, start then wait)
int func_00181E68(int a, int b, int c, int d)  {
    /* Start the job; if it started, wait for its result. */
    int r = sceMc2FormatAsync(a, b, c, d);
    if (r != 0)
        return r;
    sceMc2Sync2(0, 0, &r);
    return r;
}

/* Wipes a memory card's formatting and waits until it is done. File 2's copy of sceMc2Unformat. Out: 0, or an error
   code.
   No code in File 2 calls it.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B6258.c sceMc2Chmod (the shape donor: this wrapper copies its form, start then wait)
int func_00181EA8(int a, int b, int c, int d)  {
    /* Start the job; if it started, wait for its result. */
    int r = sceMc2UnformatAsync(a, b, c, d);
    if (r != 0)
        return r;
    sceMc2Sync2(0, 0, &r);
    return r;
}

/* Reads data from a file on the memory card and waits until it is done. Out: 0, or an error code.
   The network settings driver's card reader (my_read) calls it to read a settings file from a memory card.
   Name: Sony's, from Viewtiful Joe's symbol list (by File 1's copy).
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B6258.c sceMc2Chmod (the shape donor: this wrapper copies its form, start then wait)
int sceMc2ReadFile(int a, int b, int c, int d)  {
    /* Start the job; if it started, wait for its result. */
    int r = sceMc2ReadFileAsync(a, b, c, d);
    if (r != 0)
        return r;
    sceMc2Sync2(0, 0, &r);
    return r;
}

/* Writes data to a file on the memory card and waits until it is done. File 2's copy of sceMc2WriteFile. Out: 0, or an
   error code.
   No code in File 2 calls it.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B6258.c sceMc2Chmod (the shape donor: this wrapper copies its form, start then wait)
int func_00181F28(int a, int b, int c, int d)  {
    /* Start the job; if it started, wait for its result. */
    int r = sceMc2WriteFileAsync(a, b, c, d);
    if (r != 0)
        return r;
    sceMc2Sync2(0, 0, &r);
    return r;
}

/* Creates a file on the memory card and waits until it is done. File 2's copy of sceMc2CreateFile. Out: 0, or an error
   code.
   No code in File 2 calls it.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B6258.c sceMc2Chmod (the shape donor: this wrapper copies its form, start then wait)
int func_00181F68(int a, int b, int c, int d)  {
    /* Start the job; if it started, wait for its result. */
    int r = sceMc2CreateFileAsync(a, b, c, d);
    if (r != 0)
        return r;
    sceMc2Sync2(0, 0, &r);
    return r;
}

/* Deletes a file from the memory card and waits until it is done. File 2's copy of sceMc2Delete. Out: 0, or an error
   code.
   No code in File 2 calls it.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B6258.c sceMc2Chmod (the shape donor: this wrapper copies its form, start then wait)
int func_00181FA8(int a, int b, int c, int d)  {
    /* Start the job; if it started, wait for its result. */
    int r = sceMc2DeleteAsync(a, b, c, d);
    if (r != 0)
        return r;
    sceMc2Sync2(0, 0, &r);
    return r;
}

/* Renames a file on the memory card and waits until it is done. File 2's copy of sceMc2Rename. Out: 0, or an error
   code.
   No code in File 2 calls it.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B6258.c sceMc2Chmod (the shape donor: this wrapper copies its form, start then wait)
int func_00181FE8(int a, int b, int c, int d)  {
    /* Start the job with func_00181910 (File 2's "rename" job starter, sceMc2RenameAsync's place); if it started, wait
       for its result. */
    int r = func_00181910(a, b, c, d);
    if (r != 0)
        return r;
    sceMc2Sync2(0, 0, &r);
    return r;
}

/* Makes a folder on the memory card and waits until it is done. File 2's copy of sceMc2Mkdir. Out: 0, or an error
   code.
   No code in File 2 calls it.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B6258.c sceMc2Chmod (the shape donor: this wrapper copies its form, start then wait)
int func_00182028(int a, int b, int c, int d)  {
    /* Start the job; if it started, wait for its result. */
    int r = sceMc2MkdirAsync(a, b, c, d);
    if (r != 0)
        return r;
    sceMc2Sync2(0, 0, &r);
    return r;
}

/* Changes the folder that later card commands work in, and waits until it is done. File 2's copy of sceMc2Chdir. Out:
   0, or an error code.
   No code in File 2 calls it.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B6258.c sceMc2Chmod (the shape donor: this wrapper copies its form, start then wait)
int func_00182068(int a, int b, int c, int d)  {
    /* Start the job with func_00181710 (File 2's "change folder" job starter, sceMc2ChdirAsync's place); if it started,
       wait for its result. */
    int r = func_00181710(a, b, c, d);
    if (r != 0)
        return r;
    sceMc2Sync2(0, 0, &r);
    return r;
}

/* Lists the files in a folder of the memory card and waits for the list. Out: 0, or an error code.
   The network settings driver's card reader (my_open) calls it when it looks for a settings file on a memory card.
   Name: from Syphon Filter's decomp (by File 1's copy).
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B6258.c sceMc2Chmod (the shape donor: this wrapper copies its form, start then wait)
int sceMc2GetDir(int a, int b, int c, int d)  {
    /* Start the job; if it started, wait for its result. */
    int r = sceMc2GetDirAsync(a, b, c, d);
    if (r != 0)
        return r;
    sceMc2Sync2(0, 0, &r);
    return r;
}

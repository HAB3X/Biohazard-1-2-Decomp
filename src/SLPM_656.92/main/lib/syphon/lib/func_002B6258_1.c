// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* From Syphon Filter: The Omega Strain's decomp (zm2283145/syphon-filter-omega-strain-decomp, used with the author's
   permission): src/lib/func_002B6258.c, its sceMc2Chmod, once for each of libmc2's other synchronous calls: each
   starts its ...Async call and waits for it. Outbreak's ...Async calls take a plain int third argument (the
   donor's takes an unsigned short, which would add a 16-bit mask); everything else is the donor's. */
#define sceMc2Sync2 func_00181D30
extern void sceMc2Sync2(int a, int b, int *result);
extern int sceMc2GetInfoAsync(int a, int b, int c, int d);
extern int func_00180CF8(int a, int b, int c, int d);
extern int func_00180DA8(int a, int b, int c, int d);
extern int func_001810C8(int a, int b, int c, int d);
extern int func_001811E8(int a, int b, int c, int d);
extern int func_00181308(int a, int b, int c, int d);
extern int sceMc2DeleteAsync(int a, int b, int c, int d);
extern int func_00181910(int a, int b, int c, int d);
extern int sceMc2MkdirAsync(int a, int b, int c, int d);
extern int func_00181710(int a, int b, int c, int d);
extern int sceMc2GetDirAsync(int a, int b, int c, int d);
extern int sceMc2SearchFileAsync(int a, int b, int c, int d);
extern int func_00181A30(int a, int b, int c, int d);

// src: SYPHON src/lib/func_002B6258.c sceMc2Chmod
int sceMc2GetInfo(int a, int b, int c, int d) {
    int r = sceMc2GetInfoAsync(a, b, c, d);
    if (r != 0)
        return r;
    sceMc2Sync2(0, 0, &r);
    return r;
}

// src: SYPHON src/lib/func_002B6258.c sceMc2Chmod
int func_00181E68(int a, int b, int c, int d) {
    int r = func_00180CF8(a, b, c, d);
    if (r != 0)
        return r;
    sceMc2Sync2(0, 0, &r);
    return r;
}

// src: SYPHON src/lib/func_002B6258.c sceMc2Chmod
int func_00181EA8(int a, int b, int c, int d) {
    int r = func_00180DA8(a, b, c, d);
    if (r != 0)
        return r;
    sceMc2Sync2(0, 0, &r);
    return r;
}

// src: SYPHON src/lib/func_002B6258.c sceMc2Chmod
int sceMc2ReadFile(int a, int b, int c, int d) {
    int r = func_001810C8(a, b, c, d);
    if (r != 0)
        return r;
    sceMc2Sync2(0, 0, &r);
    return r;
}

// src: SYPHON src/lib/func_002B6258.c sceMc2Chmod
int func_00181F28(int a, int b, int c, int d) {
    int r = func_001811E8(a, b, c, d);
    if (r != 0)
        return r;
    sceMc2Sync2(0, 0, &r);
    return r;
}

// src: SYPHON src/lib/func_002B6258.c sceMc2Chmod
int func_00181F68(int a, int b, int c, int d) {
    int r = func_00181308(a, b, c, d);
    if (r != 0)
        return r;
    sceMc2Sync2(0, 0, &r);
    return r;
}

// src: SYPHON src/lib/func_002B6258.c sceMc2Chmod
int func_00181FA8(int a, int b, int c, int d) {
    int r = sceMc2DeleteAsync(a, b, c, d);
    if (r != 0)
        return r;
    sceMc2Sync2(0, 0, &r);
    return r;
}

// src: SYPHON src/lib/func_002B6258.c sceMc2Chmod
int func_00181FE8(int a, int b, int c, int d) {
    int r = func_00181910(a, b, c, d);
    if (r != 0)
        return r;
    sceMc2Sync2(0, 0, &r);
    return r;
}

// src: SYPHON src/lib/func_002B6258.c sceMc2Chmod
int func_00182028(int a, int b, int c, int d) {
    int r = sceMc2MkdirAsync(a, b, c, d);
    if (r != 0)
        return r;
    sceMc2Sync2(0, 0, &r);
    return r;
}

// src: SYPHON src/lib/func_002B6258.c sceMc2Chmod
int func_00182068(int a, int b, int c, int d) {
    int r = func_00181710(a, b, c, d);
    if (r != 0)
        return r;
    sceMc2Sync2(0, 0, &r);
    return r;
}

// src: SYPHON src/lib/func_002B6258.c sceMc2Chmod
int sceMc2GetDir(int a, int b, int c, int d) {
    int r = sceMc2GetDirAsync(a, b, c, d);
    if (r != 0)
        return r;
    sceMc2Sync2(0, 0, &r);
    return r;
}

// src: SYPHON src/lib/func_002B6258.c sceMc2Chmod
/* func_00182128: built from another file */

// src: SYPHON src/lib/func_002B6258.c sceMc2Chmod
/* func_00182168: built from another file */

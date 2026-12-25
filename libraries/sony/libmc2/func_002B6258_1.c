// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > sony > libmc2 > func_002B6258_1.c */
/* From Syphon Filter: The Omega Strain's decomp (zm2283145/syphon-filter-omega-strain-decomp, used with the author's
   permission): src/lib/func_002B6258.c, its sceMc2Chmod, once for each of libmc2's other synchronous calls: each
   starts its ...Async call (declared in include/mcjob.h) and waits for it. Each takes the same inputs as its ...Async
   call and hands them on unchanged.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "mcjob.h"

extern void sceMc2Sync2(int a, int b, int *result);

/* Writes data to a file on the memory card and waits until it is done. Out: 0 when written, or an error code.
   Name: Sony's, from Viewtiful Joe's symbol list.
   No code in File 1 calls it: the game's saves use the no-wait sceMc2WriteFileAsync (card_jobs.c) instead.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B6258.c sceMc2Chmod (the shape donor: this wrapper copies its form, start then wait)
s32 sceMc2WriteFile(s32 socket, const char *name, const void *buf, s32 offset, s32 size) {
    /* Start the job; if it started, wait for its result. */
    s32 r = sceMc2WriteFileAsync(socket, name, buf, offset, size);
    if (r != 0)
        return r;
    sceMc2Sync2(0, 0, &r);
    return r;
}

/* Creates a file on the memory card and waits until it is done. Out: 0, or an error code.
   Name: Sony's, from Viewtiful Joe's symbol list.
   No code in File 1 calls it: the game uses the no-wait sceMc2CreateFileAsync instead.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B6258.c sceMc2Chmod (the shape donor: this wrapper copies its form, start then wait)
s32 sceMc2CreateFile(s32 socket, const char *name) {
    /* Start the job; if it started, wait for its result. */
    s32 r = sceMc2CreateFileAsync(socket, name);
    if (r != 0)
        return r;
    sceMc2Sync2(0, 0, &r);
    return r;
}

/* Deletes a file from the memory card and waits until it is done. Out: 0, or an error code.
   Name: Sony's, from Viewtiful Joe's symbol list.
   No code in File 1 calls it: the game uses the no-wait sceMc2DeleteAsync instead.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B6258.c sceMc2Chmod (the shape donor: this wrapper copies its form, start then wait)
s32 sceMc2Delete(s32 socket, const char *name) {
    /* Start the job; if it started, wait for its result. */
    s32 r = sceMc2DeleteAsync(socket, name);
    if (r != 0)
        return r;
    sceMc2Sync2(0, 0, &r);
    return r;
}

/* Renames a file on the memory card and waits until it is done. Out: 0, or an error code.
   Name: from Syphon Filter's decomp.
   No code in File 1 calls it.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B6258.c sceMc2Chmod (the shape donor: this wrapper copies its form, start then wait)
s32 sceMc2Rename(s32 socket, const char *from, const char *to) {
    /* Start the job; if it started, wait for its result. */
    s32 r = sceMc2RenameAsync(socket, from, to);
    if (r != 0)
        return r;
    sceMc2Sync2(0, 0, &r);
    return r;
}

/* Makes a folder on the memory card and waits until it is done. Out: 0, or an error code.
   Name: Sony's, from Viewtiful Joe's symbol list.
   No code in File 1 calls it: the game uses the no-wait sceMc2MkdirAsync instead.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B6258.c sceMc2Chmod (the shape donor: this wrapper copies its form, start then wait)
s32 sceMc2Mkdir(s32 socket, const char *name) {
    /* Start the job; if it started, wait for its result. */
    s32 r = sceMc2MkdirAsync(socket, name);
    if (r != 0)
        return r;
    sceMc2Sync2(0, 0, &r);
    return r;
}

/* Changes the folder that later card commands work in, and waits until it is done. In: `socket`, the card
   connection; `name`, the folder; `cur`, where to put the folder's full path. Out: 0, or an error code.
   Name: Sony's, from Viewtiful Joe's symbol list.
   No code in File 1 calls it.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B6258.c sceMc2Chmod (the shape donor: this wrapper copies its form, start then wait)
s32 sceMc2Chdir(s32 socket, const char *name, char *cur) {
    /* Start the job; if it started, wait for its result. */
    s32 r = sceMc2ChdirAsync(socket, name, cur);
    if (r != 0)
        return r;
    sceMc2Sync2(0, 0, &r);
    return r;
}

// src: SYPHON src/lib/func_002B6258.c sceMc2Chmod (the shape donor: this wrapper copies its form, start then wait)
/* sceMc2SearchFile: built from another file */

// src: SYPHON src/lib/func_002B6258.c sceMc2Chmod (the shape donor: this wrapper copies its form, start then wait)
/* sceMc2GetEntSpace: built from another file */

/* Formats a memory card, wiping it and laying down an empty file system (the card's table of files and folders), and
   waits until it is done. Out: 0, or an error code.
   Name: Sony's, from Viewtiful Joe's symbol list.
   No code in File 1 calls it: the game's format choice uses the no-wait sceMc2FormatAsync instead.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B6258.c sceMc2Chmod (the shape donor: this wrapper copies its form, start then wait)
s32 sceMc2Format(s32 socket) {
    /* Start the job; if it started, wait for its result. */
    s32 r = sceMc2FormatAsync(socket);
    if (r != 0)
        return r;
    sceMc2Sync2(0, 0, &r);
    return r;
}

/* Lists the files in a folder of the memory card and waits for the list. Out: 0, or an error code.
   Name: from Syphon Filter's decomp.
   The network settings driver's card reader (my_open) calls it when it looks for a settings file on a memory card.
   Games: Both games; File 2 also has its own copy in func_002B6258_1_f2.c.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B6258.c sceMc2Chmod (the shape donor: this wrapper copies its form, start then wait)
s32 sceMc2GetDir(s32 socket, const char *name, s32 offset, s32 max, McDirEntry *ents, s32 *count) {
    /* Start the job; if it started, wait for its result. */
    s32 r = sceMc2GetDirAsync(socket, name, offset, max, ents, count);
    if (r != 0)
        return r;
    sceMc2Sync2(0, 0, &r);
    return r;
}

/* Asks a memory card about itself (is one in, its kind, formatted or not, free room) and waits for the answer. Out: 0,
   or an error code.
   Name: Sony's, from Viewtiful Joe's symbol list.
   The network settings driver's card reader (my_open) calls it when it looks at a memory card.
   Games: Both games; File 2 also has its own copy in func_002B6258_1_f2.c.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B6258.c sceMc2Chmod (the shape donor: this wrapper copies its form, start then wait)
s32 sceMc2GetInfo(s32 socket, McInfo *info) {
    /* Start the job; if it started, wait for its result. */
    s32 r = sceMc2GetInfoAsync(socket, info);
    if (r != 0)
        return r;
    sceMc2Sync2(0, 0, &r);
    return r;
}

/* Reads data from a file on the memory card and waits until it is done. Out: 0, or an error code.
   Name: Sony's, from Viewtiful Joe's symbol list.
   The network settings driver's card reader (my_read) calls it to read a settings file from a memory card.
   Games: Both games; File 2 also has its own copy in func_002B6258_1_f2.c.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B6258.c sceMc2Chmod (the shape donor: this wrapper copies its form, start then wait)
s32 sceMc2ReadFile(s32 socket, const char *name, void *buf, s32 offset, s32 size) {
    /* Start the job; if it started, wait for its result. */
    s32 r = sceMc2ReadFileAsync(socket, name, buf, offset, size);
    if (r != 0)
        return r;
    sceMc2Sync2(0, 0, &r);
    return r;
}

/* Wipes a memory card's formatting and waits until it is done. Out: 0, or an error code.
   Name: from Syphon Filter's decomp.
   No code in File 1 calls it.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B6258.c sceMc2Chmod (the shape donor: this wrapper copies its form, start then wait)
s32 sceMc2Unformat(s32 socket) {
    /* Start the job; if it started, wait for its result. */
    s32 r = sceMc2UnformatAsync(socket);
    if (r != 0)
        return r;
    sceMc2Sync2(0, 0, &r);
    return r;
}

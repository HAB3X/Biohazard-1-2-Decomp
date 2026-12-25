// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > dnas > dnas_glue.c */
/* Source: decompiled for this project from the game's code; no donor.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
/* netdnas: small pieces around the DNAS library's socket and IOP code. */

#ifdef VERSION_F2
/* File 2's lists name these routines after File 2's addresses. */
#define D_00754870 f2_D_00740670
#define D_007548F8 f2_D_007406F8
#define D_007548FC f2_D_007406FC
#define D_00754900 f2_D_00740700
#define D_0078BB18 f2_D_00761918
#define func_006C9628 f2_func_006B8D60
#define func_006FDD58 func_006ED490
#define func_007338B0 f2_func_0071F7F0
#endif

#include "http/types_5.h"

extern s32 D_007548F4;     /* socket (the network connection's handle), -1 when none */
extern s32 D_007548F8;
extern s32 D_007548FC;     /* the resolver's id */
extern s32 D_00754900;     /* semaphore: taken: abort the resolver */
extern s32 D_00754908;     /* nonzero while the connection runs over SSL */
extern s32 D_00754910;     /* the SSL channel */
extern s32 D_00754870;     /* how many users the shared lock below has */
extern s32 D_0078BB18;     /* the shared lock (a semaphore) */
extern s32 DeleteSema(s32 id);
extern s32 PollSema(s32 id);
extern s32 sceNetGlueAbort(s32 fd);
extern s32 sceNetGlueAbortResolver(s32 id);
extern s32 sceNetGlueShutdown(s32 fd, s32 how);
extern s32 sceSifRebootIop(const char *img);
extern s32 func_006C9628(s32 a);
extern s32 dnasnet_StartTimeout(void);
extern void dnasnet_StopTimeout(void);
extern void func_006FD900(s32 a);
extern void func_006FDD58(s32 a);
extern s32 func_007338B0(s32 a);

/* Does nothing.
   Part of the disc check (DNAS, Sony's online check that the disc is genuine). A stand-in the library keeps where a
   step needs a function; no call to it was found yet.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void func_006CD690(void) {
}

/* Counts one user fewer of a shared lock in the disc check library, and deletes the lock when the last user is gone.
   Part of the disc check (DNAS, Sony's online check that the disc is genuine); sceDNAS2Shutdown calls it when the
   check is over.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void func_006C9900(void) {
    D_00754870--;
    if (D_00754870 == 0) {
        DeleteSema(D_0078BB18);
    }
}

/* Breaks off what the disc check's network connection is doing: a server-name lookup if one is running, otherwise the
   send or receive. Out: the network layer's result.
   Part of the disc check (DNAS, Sony's online check that the disc is genuine). No direct call was found yet; it runs
   when a check is stopped part way.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_006CB818(void) {
    s32 r;

    if (PollSema(D_00754900) < 0) {
        r = sceNetGlueAbort(D_007548F4);
    } else {
        r = sceNetGlueAbortResolver(D_007548FC);
    }
    return r;
}

/* Closes the disc check's connection to Sony's server: the secure (SSL) layer first, then the network socket (the
   connection's handle). Out: 0.
   Part of the disc check (DNAS, Sony's online check that the disc is genuine). No direct call was found yet; it runs
   when the link to Sony's server is finished with.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_006CB5F8(void) {
    /* A time limit runs while it closes, and is cancelled at the end. */
    s32 timer = dnasnet_StartTimeout();

    if (D_00754908 != 0) {
        if (D_00754910 != 0) {
            func_006FDD58(D_00754910);
            func_006FD900(D_00754910);
            D_00754910 = 0;
        }
    }
    if (D_007548F4 >= 0) {
        sceNetGlueShutdown(D_007548F4, 0);
        D_007548F4 = -1;
    }
    D_007548F8 = 0;
    if (timer >= 0) {
        dnasnet_StopTimeout();
    }
    return 0;
}

/* Restarts the second processor (the IOP, the PlayStation 2's input/output chip) from a given file of system programs.
   It first calls a routine still named by its address (func_006C9628, likely the partner that counts a user in;
   below 0 stops here), restarts only when a
   second one (func_007338B0) gives 1 for the file, then calls func_006C9900, which counts one user fewer of the
   shared lock. In: `img`, the file. Out: the restart's result, or 0 when it was not done.
   Part of the disc check (DNAS, Sony's online check that the disc is genuine); the restart helper in dnas2.c
   (func_006C10E8) calls it.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_00732FA8(const char *img) {
    s32 r = 0;

    if (func_006C9628((s32)img) >= 0) {
        if (func_007338B0((s32)img) == 1) {
            r = sceSifRebootIop(img);
        }
        func_006C9900();
    }
    return r;
}

/* Marks a block-scrambling chaining record (RSA BSAFE's "feedback" chooser; chaining feeds each scrambled block into
   the next) to start again from a new starting value (IV): it sets the record's eleventh number to 1.
   Name: AHChooseFeedbackSetNewIVFlag, the name netdnas's library list (config/SLPM_654.28/netdnas.lib.txt) gives
   this address; the C name stays an address until a rename batch. Part of the crypto library the disc check (DNAS,
   Sony's online check that the disc is genuine) uses. No call to it was found in the C or the disassembly yet; it is
   likely reached through a table of functions.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void func_00713388(s32 *a) {
    a[10] = 1;
}

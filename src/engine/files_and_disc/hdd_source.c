/* BOTH GAMES | engine > files and disc > hdd_source.c */
/* Where the game reads its files from: the disc, or the PlayStation 2's hard disk (HDD) after the player installed the
   game to it. Building the files' paths, mounting (opening for use) and deleting the game's partition (its own part of
   the hard disk), and switching the files' source between the two. Start with switch_file_source_hdd_or_disc.

   gOptions.unk10[1] notes where the files come from: 0 no HDD, 1 no game partition on it, 2 the HDD, 3 the disc.

   Games: Both games.
   Versions: Japanese. */
#include "common.h"
#include "sce.h"
#include "options.h"
#include "gamedecl.h"
#include "engine_files_and_disc_decls.h"
#include "engine_movies_decls.h"
#include "shared_decls.h"
#include "cri/sifdev_2.h"

#ifdef VERSION_F2   /* File 2's names for these */
#endif

/* The switch of the files' source between the disc and the HDD (gFileSourceSwitch). */
typedef struct {
    u8 state;           /* 0x0: 0 idle, 2 stop the sound, 3 wait then switch, 4 done, 0x63 failed */
    u8 unk1[3];
    s32 wait;           /* 0x4: frames left */
} FileSourceSwitch;

extern char gGamePartitionName[];   /* "PP.SLPM-65428..NETBIO" (the HDD partition) */
extern char gHostPrefix2[];   /* "HST:" */
extern char gBackslashText[];   /* a backslash */
extern char gHostPfsPrefix[];   /* "HST:pfs0:" */
extern char gPfsMountPoint[];   /* "pfs0:" */
extern char gDiscPathFmt[];   /* "cdrom0:\\%s;1" */
extern char gPfsPathFmt[];   /* "pfs0:%s" */
extern char gHddPathFmt[];   /* "hdd0:%s," */
extern s32 gHddStatus;      /* the HDD's status: 0 ready, 1 not formatted, 2 unusable, 3 none */
extern s32 gHddPartitionState;      /* the game's partition: 0 none, 1 ready, 2 out of date (a file differs) */
extern s32 gFilesFromHdd;      /* files come from the HDD */
/* match: the original reaches the switch's first four bytes through four symbols of their own and the rest through
   a pointer; declared as one FileSourceSwitch the two functions come out shorter (tried) */
extern u8 gFileSourceSwitch[], D_00306671[], D_00306672[], D_00306673[];
extern s32 gFileSourceWanted[];    /* the source asked for (0 disc, 1 HDD) */

void switch_file_source_hdd_or_disc(s32 hdd);
s32 delete_game_partition(void);
s32 mount_hdd_partition_pfs0(s32 mode);
s32 unmount_pfs0(void);
void build_partition_name(char *dst, const char *name, s32 key);

/* Deletes the game's HDD partition and forgets it. Answers 0 when done; -4 when there is none (the system answered -2,
   "no such file"); -1 when the system answered -0x13 ("no such device": no usable hard disk); else -0x63 (99, any other
   failure). The install code runs it when an install is given up (abort_hdd_install).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 delete_hdd_partition(void) {
    gHddPartitionState = 0;
    switch (delete_game_partition()) {
    case 0:
        break;
    case -2:
        return -4;
    case -0x13:
        return -1;
    default:
        return -0x63;
    }
    return 0;
}

/* Switches where the game reads its files from: the HDD (hdd 1) or the disc (0), when an HDD with the game's partition
   is there. It mounts or unmounts the partition, sets the file system up again and reads the archive list again, then
   notes the new source (gOptions.unk10[1], an options byte not named yet: 0 no HDD, 1 no game partition, 2 the HDD, 3
   the disc). Runs from the install screen and from service_resource_root_switch. gHostPrefix2 ("HST:") and
   gHostPfsPrefix ("HST:pfs0:") are the start of every file path: the disc's, or the hard disk partition's.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void switch_file_source_hdd_or_disc(s32 hdd) {
    if (gHddStatus == 0) {
        if (gHddPartitionState == 1) {
            /* A change: unmount for the disc, mount for the HDD; give up when that fails. */
            if (gFilesFromHdd != hdd) {
                if (hdd == 0) {
                    if (unmount_pfs0() < 0) {
                        return;
                    }
                    reset_host_file_system(NULL, gHostPrefix2);
                } else {
                    if (mount_hdd_partition_pfs0(1) < 0) {
                        return;
                    }
                    reset_host_file_system(gBackslashText, gHostPfsPrefix);
                }
                /* Read the archive list from the new place and note where the files come from now. */
                load_netbio_partitions();
                gFilesFromHdd = hdd;
                gFilesFromHddOption[0] = hdd;
                if (hdd == 0) {
                    gOptions.unk10[1] = 3;
                } else {
                    gOptions.unk10[1] = 2;
                }
                return;
            }
        } else {
            /* An HDD without the game's partition. */
            gOptions.unk10[1] = 1;
            gFilesFromHddOption[0] = 0;
        }
    } else {
        /* No HDD that can be used. */
        gOptions.unk10[1] = 0;
        gFilesFromHddOption[0] = 0;
    }
}

/* Deletes the game's HDD partition (gGamePartitionName, with its password). Answers the system's result (0 done).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 delete_game_partition(void) {
    char path[256];

    build_partition_name(path, gGamePartitionName, 0x1234);
    return sceRemove(path);
}

/* Mounts (opens for use) the game's HDD partition as pfs0: (the name the game's file paths use), with its password.
   mode is 0 to read and write or 1 to read only; the 4 added is Sony's "check for errors" mount setting. Answers the
   system's result (below 0 failed). Runs at start-up (check_game_file_sizes), during the install
   (format_and_mount_hdd_partition) and when the game switches to reading from the hard disk.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 mount_hdd_partition_pfs0(s32 mode) {
    char path[256];

    build_partition_name(path, gGamePartitionName, 0x1234);
    return sceMount(gPfsMountPoint, path, mode | 4, NULL, 0);
}

/* Unmounts pfs0:, the game's HDD partition. Answers the system's result.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 unmount_pfs0(void) {
    return sceUmount(gPfsMountPoint);
}

/* Writes a file's disc path into dst: "cdrom0:\NAME;1", with NAME in capitals. The install code uses it to read each
   file from the disc.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void build_disc_path(char *dst, const char *name) {
    sprintf(dst, gDiscPathFmt, name);
    strupr(dst + 8);
}

/* Writes a file's path on the installed game into dst: "pfs0:NAME".
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void build_hdd_file_path(char *dst, const char *name) {
    sprintf(dst, gPfsPathFmt, name);
}

/* Writes the partition's full name into dst: "hdd0:" and name, a comma, then an 8-letter password made from key (each
   letter a digit or a letter, from the same number sequence the save scrambling uses: key times 0xB0, remainder by
   0xFF53). The game always passes key 0x1234, so the password is always the same.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void build_partition_name(char *dst, const char *name, s32 key) {
    s32 n;
    char *p;
    u16 k;
    u16 c;

    sprintf(dst, gHddPathFmt, name);
    p = dst + strlen(dst);
    k = key;
    /* Step the number on and keep its value below 128 (k & 0x7F) as a letter code when it is a digit (0x30-0x39, '0' to
       '9'), a capital (0x41-0x5A, 'A' to 'Z') or a small letter (0x61-0x7A, 'a' to 'z'), until 8 are kept. */
    for (n = 0; n < 8;) {
        if (k == 0) {
            k = 1;
        }
        k = k * 0xB0 % 0xFF53;
        c = k & 0x7F;
        if ((c >= 0x30 && c <= 0x39) || (c >= 0x41 && c <= 0x5A) || (c >= 0x61 && c <= 0x7A)) {
            *p++ = c;
            n++;
        }
    }
    *p = 0;
}

/* Asks for the files' source to change (hdd 0 the disc, 1 the HDD) and starts the switch from its first step;
   service_resource_root_switch does it over the next frames. Runs when the player agrees to switch before entering an
   area or a room that needs the other source.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void begin_resource_root_switch(s32 hdd) {
    gFileSourceWanted[0] = hdd;
    gFileSourceSwitch[0] = 0;
    /* The three bytes after the switch's state (its unk1; no code reads them). */
    D_00306671[0] = 0;
    D_00306672[0] = 0;
    D_00306673[0] = 0;
}

/* Runs the switch begin_resource_root_switch asked for, one step a frame. Answers 0 when there is nothing to switch or
   it is done, 1 while it works, -1 when it failed.

   Step map (state): 0 already there: done, else go on; 2 stop the music streams and any movie, wait 20 frames (two
   thirds of a second at 30 a second); 3 after the wait, switch (failed: 0x63); 4 done; 0x63 failed. Step 3 also sets a
   second 20-frame wait, but step 4 answers "done" at once and nothing counts that wait down, so there is no second
   wait. Where the files come from now is the options byte gOptions.unk10[1] (not named yet): 2 the HDD, 3 the disc.
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
s32 service_resource_root_switch(void) {
    FileSourceSwitch *s = (FileSourceSwitch *)gFileSourceSwitch;

    switch (gFileSourceSwitch[0]) {
    case 0:
        /* Step 0: the files already come from the place asked for: nothing to do. */
        if (gFileSourceWanted[0] == 1 && gOptions.unk10[1] == 2) {
            return 0;
        }
        if (gFileSourceWanted[0] == 0 && gOptions.unk10[1] == 3) {
            return 0;
        }
        s->state = 2;
        break;
    case 1:
        break;
    case 2:
        /* Step 2: stop the streamed sound and any movie, which read from the old place, then wait 20 frames. */
        stop_three_stream_channels();
        Movie_Destroy();
        s->wait = 20;
        s->state++;
        break;
    case 3:
        /* Step 3: after the wait, switch; when the source did not change it failed. */
        if (--s->wait == 0) {
            switch_file_source_hdd_or_disc(gFileSourceWanted[0]);
            if (gFilesFromHdd != gFileSourceWanted[0]) {
                s->state = 0x63;
            } else {
                s->wait = 20;
                s->state++;
            }
        }
        break;
    case 4:
        return 0;
    case 0x63:
        return -1;
    }
    return 1;
}

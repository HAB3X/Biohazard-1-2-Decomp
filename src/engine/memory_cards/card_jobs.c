/* BOTH GAMES | engine > memory cards > card_jobs.c */
/* Memory card jobs: check the card, load, save, format and list. A job is a small task that runs one step a frame (so
   the game keeps drawing while the card works): McActMain runs the current job's function from the table mc_act_jmp,
   and McActResult gives its answer (-1 while it runs; 0 done; MC_NO_CARD and the other codes in mcjob.h). Each step
   calls one card command (mc_check_card, mc_write_file and the rest), which asks Sony's card library (sceMc2) and waits
   for it: -1 still waiting, else its answer. A save is a folder (directory) on the card holding a few files; the card's
   room is counted in clusters (1 KB blocks). The "save layout" (mc_file_tbl) lists a save's folder, files and sizes.
   Start with McActMain.
   Games: Both games.
   Versions: Japanese. */
#include "common.h"
#include "options.h"
#include "cri.h"
#include "sce.h"
#include "mcjob.h"
#include "src/engine/memory_cards/card_jobs.h"
#include "src/engine/memory_cards/save_work.h"

/* Used by the US and PAL code below only. */
void ADXM_Lock(void);
void ADXM_Unlock(void);

s32 mc_format(McJob *mc);
s32 mc_unformat(McJob *mc);
s32 mc_delete_dir(McJob *mc);
void mc_act_return(McJob *mc);

#ifdef VERSION_F2
#define SAVE_KB 1152
#else
#define SAVE_KB 1024
#endif

#ifdef VERSION_F2   /* File 2 keeps the save's directory name in the job */
#define SAVE_DIR_NAME mc->dir
#else
#define SAVE_DIR_NAME d->files[0].name
#endif

/* mc_sync: memory card step, sync.
   0 when the last memory card command has finished, -1 while it runs. Every card step below calls it first, each
   frame, so a step waits until the card is free.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
s32 mc_sync(McJob *mc) {
    return -(sceMc2CheckAsync(&mc->mcCmd, &mc->mcResult) == 0);
}

/* mc_check_card: memory card step, check card.
   Is there a card in the port? Returns -1 while checking, else the card state: 0 none, 1 there, 2 just put in,
   3 not formatted (then it counts the card as empty, 8000 clusters). A card that is not a PlayStation 2 card (the
   library's card type 2), such as a PlayStation 1 card, counts as none. Every job that reads or writes the card runs it
   first; its answer picks the message you see ("no memory card", "not formatted").
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese. */
s32 mc_check_card(McJob *mc) {
    s32 st;

    /* Code note: the jumps (goto) go to pieces of code the steps share, as in the original; written out in full the
       rebuilt code grows (tried on mc_mkdir). */
    switch (mc->sub) {
    case 0:
        /* Step 0: wait for the last command, then try up to three times. */
        if (mc_sync(mc) < 0) {
            break;
        }
        mc->sub++;
        mc->retries = 3;
    case 1:
        /* Step 1: ask for the card's details; no answer three times: no card. */
        if (sceMc2GetInfoAsync(gCardSockets[mc->port], &gCardInfo) < 0) {
            if (--mc->retries > 0) {
                break;
            }
        none:
            mc->sub = 0;
            mc->card[mc->port] = 0;
            mc->free[mc->port] = 0;
            return 0;
        }
        mc->sub++;
        break;
    case 2:
        /* Step 2: read the answer. */
        if (mc_sync(mc) < 0) {
            break;
        }
        switch ((u16)mc->mcResult) {
        case 0:
            /* A card that was there before. */
            st = 1;
        found:
            /* Not a PlayStation 2 card (type 2): treat it as no card. */
            if (gCardInfo.type != 2) {
                goto none;
            }
            if (gCardInfo.formatted == 0) {
                goto retry;
            }
            mc->card[mc->port] = st;
            mc->free[mc->port] = gCardInfo.freeClusters;
            goto done;
        case MC2_NEW_CARD:
            /* A card just put in: note its port. */
            mc->newCards |= 1 << mc->port;
            st = 2;
            goto found;
        case MC2_UNFORMATTED:
            /* Not formatted: ask again; after three tries count it as an empty unformatted card. */
        retry:
            if (--mc->retries > 0) {
            again:
                mc->sub = 1;
                return -1;
            }
            mc->card[mc->port] = 3;
            mc->free[mc->port] = MC2_CARD_CLUSTERS;
            goto done;
        default:
            /* Any other answer: ask again, then give up (no card). */
            if (--mc->retries > 0) {
                goto again;
            }
            goto none;
        }
    done:
        mc->sub = 0;
        return mc->card[mc->port];
    }
    return -1;
}

/* mc_check_file: memory card step, check file.
   Looks for the save's file: 0 found, 1 not there, 3 no save directory, 2 error. A request the card library will not
   start also answers 1. The load and save jobs run it to see whether you have a save on the card.
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese. */
s32 mc_check_file(McJob *mc) {
    s32 r;

    switch (mc->sub) {
    case 0:
        /* Step 0: ask whether the file is there. */
        if (mc_sync(mc) < 0) {
            break;
        }
        if (sceMc2SearchFileAsync(gCardSockets[mc->port], mc->path, &gCardDirEntry) < 0) {
            return 1;
        }
        mc->sub++;
        break;
    case 1:
        /* Step 1: read the answer. */
        if (mc_sync(mc) < 0) {
            break;
        }
        mc->sub = 0;
        switch ((u16)mc->mcResult) {
        case 0:
            r = 0;
            break;
        case MC2_NO_ENTRY:
            r = 1;
            break;
        case MC2_NO_DIR:
            r = 3;
            break;
        default:
            r = 2;
            break;
        }
        return r;
    }
    return -1;
}

/* mc_read_file: memory card step, read file.
   Reads the save's file into mc->buf: 0 done, 1 error. The load jobs run it while "Loading" shows on screen.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
s32 mc_read_file(McJob *mc) {
    switch (mc->sub) {
    case 0:
        /* Step 0: start reading the file. */
        if (mc_sync(mc) < 0) {
            break;
        }
        if (sceMc2ReadFileAsync(gCardSockets[mc->port], mc->path, (void *)mc->buf, 0, (u32)mc->size) < 0) {
            return 1;
        }
        mc->sub++;
        break;
    case 1:
        /* Step 1: wait; the answer is 0 when it worked. */
        if (mc_sync(mc) < 0) {
            break;
        }
        mc->sub = 0;
        return mc->mcResult < 0;
    }
    return -1;
}

/* mc_mkdir: memory card step, mkdir.
   Makes the save directory (an existing one is fine), then sets its access rights when the save's layout asks for it
   (McJob.setAttributes). The save job runs it while "Saving" shows on screen.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
s32 mc_mkdir(McJob *mc) {
    /* Code note: the jumps (goto) go to pieces of code the steps share, as in the original; written out in full the
       rebuilt code grows (tried). */
    switch (mc->sub) {
    case 0:
        /* Step 0: start making the folder. */
        if (mc_sync(mc) < 0) {
            break;
        }
        if (sceMc2MkdirAsync(gCardSockets[mc->port], mc->path) < 0) {
            return 1;
        }
        mc->sub++;
        break;
    case 1:
        /* Step 1: a folder that is there already is fine; then, when the layout asks, set its access rights. */
        if (mc_sync(mc) < 0) {
            break;
        }
        if ((u16)mc->mcResult == MC2_EXISTS) {
            mc->mcResult = 0;
        ok:
            mc->sub = 0;
            return 0;
        }
        if (mc->mcResult < 0) {
        fail:
            mc->sub = 0;
            return 1;
        }
        if (mc->setAttributes == 0) {
            goto ok;
        }
        /* 0xF: all four of the card library's access marks on (read, write, run, and "may not be copied"). */
        if (sceMc2ChmodAsync(gCardSockets[mc->port], mc->path, 0xF) < 0) {
            goto fail;
        }
        mc->sub++;
        break;
    case 2:
        /* Step 2: wait for the access rights. */
        if (mc_sync(mc) < 0) {
            break;
        }
        mc->sub = 0;
        return mc->mcResult < 0;
    }
    return -1;
}

/* mc_create_file: memory card step, create file.
   Creates the file mc->path: 0 done, 1 failed, -1 while busy. The save job runs it while "Saving" shows on screen.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
s32 mc_create_file(McJob *mc) {
    switch (mc->sub) {
    case 0:
        /* Step 0: start making the file. */
        if (mc_sync(mc) < 0) {
            break;
        }
        if (sceMc2CreateFileAsync(gCardSockets[mc->port], mc->path) < 0) {
            return 1;
        }
        mc->sub++;
        break;
    case 1:
        /* Step 1: wait; the answer is 0 when it worked. */
        if (mc_sync(mc) < 0) {
            break;
        }
        mc->sub = 0;
        return mc->mcResult < 0;
    }
    return -1;
}

/* mc_write_file: mc_ stands for memory card step.
   Writes mc->size bytes from mc->buf into the file mc->path. Returns 0 when done, 1 when it failed, -1 while busy.
   The save job runs it while "Saving" shows on screen.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
s32 mc_write_file(McJob *mc) {
    switch (mc->sub) {
    case 0:
        /* Step 0: start writing. */
        if (mc_sync(mc) < 0) {
            break;
        }
        if (sceMc2WriteFileAsync(gCardSockets[mc->port], mc->path, (void *)mc->buf, 0, (u32)mc->size) < 0) {
            return 1;
        }
        mc->sub++;
        break;
    case 1:
        /* Step 1: wait; the answer is 0 when it worked. */
        if (mc_sync(mc) < 0) {
            break;
        }
        mc->sub = 0;
        return mc->mcResult < 0;
    }
    return -1;
}

/* mc_delete_file: mc_ stands for memory card step.
   Deletes the file mc->path. Returns 0 when done, 1 when it failed, -1 while busy. The save job runs it to remove a
   file of the wrong size before it makes it again.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 mc_delete_file(McJob *mc) {
    switch (mc->sub) {
    case 0:
        /* Step 0: start deleting. */
        if (mc_sync(mc) < 0) {
            break;
        }
        if (sceMc2DeleteAsync(gCardSockets[mc->port], mc->path) < 0) {
            return 1;
        }
        mc->sub++;
        break;
    case 1:
        /* Step 1: wait; the answer is 0 when it worked. */
        if (mc_sync(mc) < 0) {
            break;
        }
        mc->sub = 0;
        return mc->mcResult < 0;
    }
    return -1;
}

/* mc_format: memory card step, format.
   Formats the card: 0 done, 1 failed, -1 while busy. The other one-command jobs below answer the same way.
   Runs after you answer Yes to "format this memory card?" (job 5, mc_act_format).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
s32 mc_format(McJob *mc) {
    switch (mc->sub) {
    case 0:
        /* Step 0: start formatting. */
        if (mc_sync(mc) < 0) {
            break;
        }
        if (sceMc2FormatAsync(gCardSockets[mc->port]) < 0) {
            return 1;
        }
        mc->sub++;
        break;
    case 1:
        /* Step 1: wait; the answer is 0 when it worked. */
        if (mc_sync(mc) < 0) {
            break;
        }
        mc->sub = 0;
        return mc->mcResult < 0;
    }
    return -1;
}

/* mc_unformat: mc_ stands for memory card step.
   Unformats the card (wipes it back to blank). Returns 0 when done, 1 when it failed, -1 while busy.
   Only job 6 (mc_act_unformat) runs it, and nothing in the game starts that job: it is left over from Capcom's
   shared card code.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
s32 mc_unformat(McJob *mc) {
    switch (mc->sub) {
    case 0:
        /* Step 0: start. */
        if (mc_sync(mc) < 0) {
            break;
        }
        if (sceMc2UnformatAsync(gCardSockets[mc->port]) < 0) {
            return 1;
        }
        mc->sub++;
        break;
    case 1:
        /* Step 1: wait; the answer is 0 when it worked. */
        if (mc_sync(mc) < 0) {
            break;
        }
        mc->sub = 0;
        return mc->mcResult < 0;
    }
    return -1;
}

/* Deletes the save's folder: first its files one at a time (when deleteFiles is set), then the folder itself. Returns 0
   when done, 1 when it failed, -1 while busy.
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese. */
s32 mc_delete_dir(McJob *mc) {
    /* Code note: the jumps (goto) go to pieces of code the steps share, as in the original (as in mc_mkdir). */
    switch (mc->sub) {
    case 0:
        /* Step 0: list the folder's files (or go straight to the folder). */
        if (mc_sync(mc) < 0) {
            break;
        }
        if (mc->deleteFiles == 0) {
            goto dir;
        }
    list:
        sprintf(gCardDirPattern, gCardDirPatternFmt, mc->path);
        mc->sub++;
    case 1:
        /* Step 1: ask for the folder's first file. */
        if (sceMc2GetDirAsync(gCardSockets[mc->port], gCardDirPattern, 0, 1, &gCardDirEntry, &mc->count) < 0) {
        fail:
            mc->sub = 0;
            return 1;
        }
        mc->sub++;
        break;
    case 2:
        /* Step 2: delete that file, or when none is left, the folder. */
        if (mc_sync(mc) < 0) {
            break;
        }
        if (mc->mcResult < 0) {
            goto fail;
        }
        if (mc->count > 0) {
            sprintf(gCardDirPattern, gCardPathFmt, mc->path, gCardDirEntry.name);
            mc->flags = 0;
        } else {
        dir:
            sprintf(gCardDirPattern, gStringFmt, mc->path);
            mc->flags = 1;
        }
        if (sceMc2DeleteAsync(gCardSockets[mc->port], gCardDirPattern) < 0) {
            goto fail;
        }
        mc->sub = 3;
        break;
    case 3:
        /* Step 3: wait; after a file, list again; after the folder, done. */
        if (mc_sync(mc) < 0) {
            break;
        }
        if (mc->mcResult < 0) {
            goto fail;
        }
        mc->sub = 0;
        if (mc->flags == 0) {
            goto list;
        }
        return 0;
    }
    return -1;
}

/* Lists the folder mc->path into mc->buf (up to 256 entries; the count goes in mc->count). Returns 0 when done, 1 when
   it failed, -1 while busy. Job 9 runs it when the network settings screen looks for its settings file on a card.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
s32 mc_get_dir(McJob *mc) {
    switch (mc->sub) {
    case 0:
        /* Step 0: start listing. */
        if (mc_sync(mc) < 0) {
            break;
        }
        mc->count = 0;
        if (sceMc2GetDirAsync(gCardSockets[mc->port], mc->path, 0, 0x100, (McDirEntry *)mc->buf, &mc->count) < 0) {
            return 1;
        }
        mc->sub++;
        break;
    case 1:
        /* Step 1: wait; the answer is 0 when it worked. */
        if (mc_sync(mc) < 0) {
            break;
        }
        mc->sub = 0;
        return mc->mcResult < 0;
    }
    return -1;
}

#ifdef VERSION_F2
/* McActInit: memory card job, set up.
   Prepares the memory card work for the given save layout (which save's folder and files to use), with no job
   running. File 2 also keeps the layout's fifth file's name (the directory it works in).
   Runs before each card screen starts: the save and load screens, the boot check, the network save screens.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: File 2 only.
   Versions: Japanese. */
void McActInit(s32 layout) {
    MemcardWork.step = 0;
    MemcardWork.sub = 0;
    MemcardWork.job = 0;
    MemcardWork.layout = layout;
    MemcardWork.file_no = 0;
    strcpy((char *)MemcardWork.dir, mc_file_tbl[layout]->files[4].name);
}
#else
/* McActInit: memory card job, set up.
   Prepares the memory card work for the given save layout (which save's folder and files to use), with no job
   running.
   Runs before each card screen starts: the save and load screens, the boot check, the network save screens.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: File 1 only.
   Versions: Japanese. */
void McActInit(s32 layout) {
    MemcardWork.layout = layout;
    MemcardWork.step = 0;
    MemcardWork.sub = 0;
    MemcardWork.job = 0;
}
#endif

/* McActMain: memory card job, main.
   Runs one step of the current memory card job. Runs every frame while a card screen is up. Around the step it holds
   the sound streaming's lock (adxm_lock_counted), so the music's disc reading does not run in the middle of a card
   command.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
void McActMain(void) {
#ifdef VERSION_F2_PAL
    ADXM_Lock();
#else
    adxm_lock_counted();
#endif
    mc_act_jmp[MemcardWork.job](&MemcardWork);
#ifdef VERSION_F2_PAL
    ADXM_Unlock();
#else
    adxm_unlock_counted();
#endif
}

/* McActStopSet: memory card job, stop set.
   Ends the current memory card job (the result is not used) and clears the "writing" mark. Runs when a job ends
   (mc_act_return) and when the network save screens stop a save.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
// src: MH1-SYM 0x0027FEA0
void McActStopSet(s32 result) {
    MemcardWork.job = 0;
    MemcardWork.writing = 0;
}

/* Job 0: no job. Does nothing.
   Name: from Monster Hunter 1's symbols.
   Games: File 1 only.
   Versions: Japanese. */
// src: MH1-SYM 0x0027FEC0
void mc_act_stop(McJob *mc) {
}

/* Ends the memory card job once its result is set (a result of -1: still running).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0027FED0
void mc_act_return(McJob *mc) {
    if (mc->result != -1) {
        McActStopSet(mc->result);
    }
}

/* McActCheckSet: memory card job, check set.
   Starts job 1 (check the card in port 0). Runs when a card screen starts watching for cards: the boot check, the
   network screens, the load screen.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
void McActCheckSet(void) {
    MemcardWork.step = 0;
    MemcardWork.sub = 0;
    MemcardWork.job = 1;
    MemcardWork.result = -1;
    MemcardWork.port = 0;
}

/* Job 1: checks the card in each port in turn, one port per finished check, so the game always knows whether a card is
   there. It never ends.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x003DF6E0
// src: MH1-SYM 0x0027FF40
void mc_act_check(McJob *mc) {
    if (mc_check_card(mc) >= 0) {
        if (++mc->port >= mc->ports) {
            mc->port = 0;
        }
    }
}

/* McActLoadSet: memory card job, load set.
   Starts job 2: load the save from the card in port into buf. Runs when you pick Load (the load screens) and when the
   network screens load their file.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: File 1 only.
   Versions: Japanese. */
void McActLoadSet(s32 port, s32 buf) {
    SaveDesc *d = mc_file_tbl[MemcardWork.layout];

    MemcardWork.job = 2;
    MemcardWork.result = -1;
    MemcardWork.step = 0;
    MemcardWork.sub = 0;
    MemcardWork.port = port;
    MemcardWork.buf = buf;
    sprintf(MemcardWork.path, gCardPathFmt, d->files[0].name, d->files[0].name);
    MemcardWork.size = d->files[0].size;
}

/* Job 2: loads the save. Checks the card, checks the save file is there with the right size, and reads it. The result:
   0 loaded; MC_NO_CARD (no card, or the check failed), MC_UNFORMATTED, MC_NO_SAVE, MC_BAD_SAVE (wrong size) or
   MC_BROKEN (the save's folder is missing or the read failed). Runs every frame while "Loading" shows; the result picks
   the message you see next.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
void mc_act_load(McJob *mc) {
    switch (mc->step) {
    case 0:
        /* Step 0: is there a formatted card? */
        switch (mc_check_card(mc)) {
        case 0:
            mc->result = MC_NO_CARD;
            break;
        case 3:
            mc->result = MC_UNFORMATTED;
            break;
        case 1:
        case 2:
            mc->step++;
            break;
        }
        break;
    case 1:
        /* Step 1: is the save file there, with the right size? */
        switch (mc_check_file(mc)) {
        case 0:
            if (gCardDirEntry.size != mc->size) {
                mc->step = 0;
                mc->result = MC_BAD_SAVE;
            }
            else {
                mc->step++;
            }
            break;
        case 1:
            mc->step = 0;
            mc->result = MC_NO_SAVE;
            break;
        case 2:
            mc->step = 0;
            mc->result = MC_NO_CARD;
            break;
        case 3:
            mc->step = 0;
            mc->result = MC_BROKEN;
            break;
        }
        break;
    case 2:
        /* Step 2: read it. */
        switch (mc_read_file(mc)) {
        case 0:
            mc->step = 0;
            mc->result = 0;
            break;
        case 1:
            mc->step = 0;
            mc->result = MC_BROKEN;
            break;
        }
        break;
    }
    mc_act_return(mc);
}

#ifdef VERSION_F2
/* McActSave0Set: memory card job, save 0 set.
   Starts job 3: check for the save and read it into buf. Runs when a save or load screen first looks at the card, and
   at the boot check.
   Name: from Monster Hunter 1's symbols.
   Games: File 2 only.
   Versions: Japanese. */
// src: MH1-SYM 0x00280180
void McActSave0Set(s32 port, s32 buf, s32 flags) {
    SaveDesc *d = mc_file_tbl[MemcardWork.layout];

    MemcardWork.job = 3;
    MemcardWork.result = -1;
    MemcardWork.step = 0;
    MemcardWork.sub = 0;
    MemcardWork.port = port;
    MemcardWork.buf = buf;
    MemcardWork.flags = flags;
    sprintf(MemcardWork.path, gCardPathFmt, (char *)MemcardWork.dir, (char *)MemcardWork.dir);
    MemcardWork.size = d->files[4].size;
    memset((void *)MemcardWork.buf, 0, MemcardWork.size);
}
#else
/* McActSave0Set: memory card job, save 0 set.
   Starts job 3: check for the save and read it into buf. Runs when a save or load screen first looks at the card, and
   at the boot check.
   Name: from Monster Hunter 1's symbols.
   Games: File 1 only.
   Versions: Japanese. */
// src: MH1-SYM 0x00280180
void McActSave0Set(s32 port, s32 buf, s32 flags) {
    SaveDesc *d = mc_file_tbl[MemcardWork.layout];

    MemcardWork.job = 3;
    MemcardWork.result = -1;
    MemcardWork.step = 0;
    MemcardWork.sub = 0;
    MemcardWork.port = port;
    MemcardWork.buf = buf;
    MemcardWork.flags = flags;
    sprintf(MemcardWork.path, gCardPathFmt, d->files[0].name, d->files[0].name);
    MemcardWork.size = d->files[0].size;
}
#endif

#ifdef VERSION_F2
/* Job 3 in File 2: reads the save when there is one (with flags 0 it only checks it is there); when there is none, it
   checks the card has room to make one. The result: 0 found (or read); MC_NO_SAVE none but room for it; MC_NO_ROOM;
   MC_NO_CARD (no card), MC_UNFORMATTED (not formatted), MC_BAD_SAVE (a save of the wrong size) or MC_BROKEN (it
   could not be read). Runs every frame while the screen checks the card; the result picks the message you see.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void mc_act_read_or_check_room(McJob *mc) {
    SaveDesc *d = mc_file_tbl[mc->layout];

    switch (mc->step) {
    case 0:
        /* Step 0: is there a formatted card? */
        switch (mc_check_card(mc)) {
        case 0:
            mc->result = MC_NO_CARD;
            break;
        case 3:
            mc->result = MC_UNFORMATTED;
            break;
        case 1:
        case 2:
            mc->step++;
            break;
        }
        break;
    case 1:
        /* Step 1: is the save file there? None: look for the save's folder instead (step 3). */
        switch (mc_check_file(mc)) {
        case 0:
            if (gCardDirEntry.size != mc->size) {
                mc->step = 0;
                mc->result = MC_BAD_SAVE;
            }
            else if (mc->flags == 0) {
                mc->step = 0;
                mc->result = 0;
            }
            else {
                mc->step++;
            }
            break;
        case 1:
            mc->step += 2;
            strcpy(mc->path, (char *)mc->dir);
            mc->size = 0;
            break;
        case 2:
            mc->step = 0;
            mc->result = MC_NO_CARD;
            break;
        case 3:
            mc->step = 0;
            mc->result = MC_BROKEN;
            break;
        }
        break;
    case 2:
        /* Step 2: read it; a short read is MC_BROKEN. */
        switch (mc_read_file(mc)) {
        case 0:
            mc->step = 0;
            if (mc->mcResult == mc->size) {
                mc->result = 0;
            } else {
                mc->result = MC_BROKEN;
            }
            break;
        case 1:
            mc->step = 0;
            mc->result = MC_BROKEN;
            break;
        }
        break;
    case 3:
        /* Step 3: no save file. The folder is there: answer 0; else answer whether the card has room. */
        switch (mc_check_file(mc)) {
        case 0:
            mc->step = 0;
            mc->result = 0;
            break;
        case 1:
            mc->step = 0;
            if (mc->free[mc->port] >= d->blocks) {
                mc->result = MC_NO_SAVE;
            } else {
                mc->result = MC_NO_ROOM;
            }
            break;
        case 2:
            mc->step = 0;
            mc->result = MC_NO_CARD;
            break;
        case 3:
            mc->step = 0;
            mc->result = MC_BROKEN;
            break;
        }
        break;
    }
    mc_act_return(mc);
}
#endif

/* Job 3 in File 1: reads the save when there is one (with flags 0 it only checks it is there); when there is none, it
   answers whether the card has room to make one. The result: 0 found (or read); MC_NO_SAVE none but room for it;
   MC_NO_ROOM; MC_NO_CARD (no card), MC_UNFORMATTED (not formatted), MC_BAD_SAVE (a save of the wrong size) or
   MC_BROKEN (it could not be read). Runs every frame while the screen checks the card; the result picks the message
   you see.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: File 1 only.
   Versions: Japanese. */
void mc_act_save0(McJob *mc) {
    SaveDesc *d = mc_file_tbl[mc->layout];

    switch (mc->step) {
    case 0:
        /* Step 0: is there a formatted card? */
        switch (mc_check_card(mc)) {
        case 0:
            mc->result = MC_NO_CARD;
            break;
        case 3:
            mc->result = MC_UNFORMATTED;
            break;
        case 1:
        case 2:
            mc->step++;
            break;
        }
        break;
    case 1:
        /* Step 1: is the save file there, with the right size? None: answer whether there is room. */
        switch (mc_check_file(mc)) {
        case 0:
            if (gCardDirEntry.size != mc->size) {
                mc->step = 0;
                mc->result = MC_BAD_SAVE;
            } else if (mc->flags == 0) {
                mc->step = 0;
                mc->result = 0;
            } else {
                mc->step++;
            }
            break;
        case 1:
            mc->step = 0;
            if (mc->free[mc->port] >= d->blocks) {
                mc->result = MC_NO_SAVE;
            } else {
                mc->result = MC_NO_ROOM;
            }
            break;
        case 2:
            mc->step = 0;
            mc->result = MC_NO_CARD;
            break;
        case 3:
            mc->step = 0;
            mc->result = MC_BROKEN;
            break;
        }
        break;
    case 2:
        /* Step 2: read it; a short read is MC_BROKEN, a card pulled out MC_NO_CARD. */
        switch (mc_read_file(mc)) {
        case 0:
            mc->step = 0;
            if (mc->mcResult == mc->size) {
                mc->result = 0;
            } else {
                mc->result = MC_BROKEN;
            }
            break;
        case 1:
            mc->step = 0;
            /* 0x13 (19) is the card library's answer when the card was pulled out. */
            switch ((u16)mc->mcResult) {
            case 0x13:
                mc->result = MC_NO_CARD;
                break;
            default:
                mc->result = MC_BROKEN;
                break;
            }
            break;
        }
        break;
    }
    mc_act_return(mc);
}

#ifdef VERSION_F2
/* McActSaveSet: memory card job, save set.
   Starts job 4, which writes each used file of the save layout to the card (mc_act_save). In File 2, buf holds
   files 4 to 6 one after another. Files 5 and 6 go in the job's mask: when they are on the card already they are left
   as they are, so only file 4 is always written.
   Runs when you pick Save or overwrite a save, and when the network screens save their settings.
   Name: from Monster Hunter 1's symbols.
   Code note: the loop and the last line reach the work through the short name mc, the first lines through its full
   name (MemcardWork), as the original does.
   Games: File 2 only.
   Versions: Japanese. */
void McActSaveSet(s32 port, s32 buf) {
    s32 i;
    McJob *mc = &MemcardWork;
    SaveDesc *d = mc_file_tbl[MemcardWork.layout];

    MemcardWork.result = -1;
    MemcardWork.port = port;
    MemcardWork.job = 4;
    MemcardWork.step = 0;
    MemcardWork.sub = 0;
    MemcardWork.file = 0;
    MemcardWork.mask = 0;
    for (i = 4; i < SAVE_FILES; i++) {
        d->files[i].data = buf;
        buf += d->files[i].size;
        if (i != 4) {
            mc->mask |= 1 << i;
        }
    }
    mc->writing = 1;
}
#else
/* McActSaveSet: memory card job, save set.
   Starts job 4, which writes each used file of the save layout to the card (mc_act_save). In File 1, file 0 is
   written from buf.
   Runs when you pick Save or overwrite a save, and when the network screens save their settings.
   Name: from Monster Hunter 1's symbols.
   Games: File 1 only.
   Versions: Japanese. */
void McActSaveSet(s32 port, s32 buf) {
    SaveDesc *d = mc_file_tbl[MemcardWork.layout];

    MemcardWork.job = 4;
    MemcardWork.result = -1;
    MemcardWork.step = 0;
    MemcardWork.sub = 0;
    MemcardWork.file = 0;
    MemcardWork.port = port;
    MemcardWork.buf = buf;
    sprintf(MemcardWork.path, gCardPathFmt, d->files[0].name, d->files[0].name);
    MemcardWork.size = d->files[0].size;
    MemcardWork.writing = 1;
}
#endif

/* Job 4: writes the save. It checks the card, makes the save's folder and its icon file, then writes each file the
   layout uses, deleting and making again any file of the wrong size. The result: 0 saved; MC_NO_CARD, MC_UNFORMATTED or
   MC_BROKEN.

   Steps: 0 check the card, 1 make the folder, 2 pick the next file, 3 check it, 4 delete it, 5 make it, 6 write it
   (then back to 2 for the next file).
   Name: from Monster Hunter 1's symbols.

   Games: Both games.
   Versions: Japanese. */
void mc_act_save(McJob *mc) {
    /* Code note: the loop over the files is written as jumps (goto file, goto next), and other jumps go to pieces of
       code the steps share, as in the original (as in mc_mkdir). Runs every frame while "Saving" shows. */
    SaveDesc *d = mc_file_tbl[mc->layout];

    switch (mc->step) {
    case 0:
        /* Step 0: is there a formatted card? Fill in the icon file and name the folder. */
        switch (mc_check_card(mc)) {
        case 0:
            mc->result = MC_NO_CARD;
            break;
        case 3:
            mc->result = MC_UNFORMATTED;
            break;
        case 1:
        case 2:
            mc->step++;
            fill_card_icon_sys(mc);
            sprintf(mc->path, gStringFmt, SAVE_DIR_NAME);
            mc->setAttributes = d->setAttributes;
            break;
        }
        break;
    case 1:
        /* Step 1: make the folder. */
        switch (mc_mkdir(mc)) {
        case 0:
            mc->step++;
            mc->file = 0;
            break;
        case 1:
            mc->step = 0;
            mc->result = MC_BROKEN;
            break;
        }
        break;
    case 2:
    /* Step 2: the next file the layout uses (one it does not use is skipped). */
    file:
        if ((mc->used = d->files[mc->file].used) == 0) {
            goto next;
        }
        sprintf(mc->path, gCardPathFmt, SAVE_DIR_NAME, d->files[mc->file].name);
#ifdef VERSION_F2
        mc->buf = d->files[mc->file].data;
#else
        if (mc->file > 0) {     /* file 0 is written from the buf McActSaveSet gave */
            mc->buf = d->files[mc->file].data;
        }
#endif
        mc->size = d->files[mc->file].size;
        mc->step++;
    case 3:
        /* Step 3: is the file there? Wrong size: delete it; right size: write over it (a file whose "used" mark is 1
           is kept as it is); not there: make it. */
        switch (mc_check_file(mc)) {
        case 0:
            /* File 2: a file in the mask (files 5 and 6) that is already there is skipped. */
#ifdef VERSION_F2
            if (mc->mask & (1 << mc->file)) {
                goto next;
            }
#endif
            if (gCardDirEntry.size != mc->size) {
                mc->step++;
            } else {
                if (mc->used == 1) {
                    goto next;
                }
                mc->step += 3;
            }
            break;
        case 1:
            mc->step += 2;
            break;
        case 2:
            mc->step = 0;
            mc->result = MC_NO_CARD;
            break;
        case 3:
            mc->step = 0;
            mc->result = MC_BROKEN;
            break;
        }
        break;
    case 4:
        /* Step 4: delete the file. */
        switch (mc_delete_file(mc)) {
        case 0:
            mc->step++;
            break;
        case 1:
            mc->step = 0;
            mc->result = MC_BROKEN;
            break;
        }
        break;
    case 5:
        /* Step 5: make the file. */
        switch (mc_create_file(mc)) {
        case 0:
            mc->step++;
            break;
        case 1:
            mc->step = 0;
            mc->result = MC_BROKEN;
            break;
        }
        break;
    case 6:
        /* Step 6: write it, then go on to the next file; after the last, done. */
        switch (mc_write_file(mc)) {
        case 0:
        next:
            if (++mc->file < SAVE_FILES) {
                mc->step = 2;
                goto file;
            } else {
                mc->step = 0;
                mc->result = 0;
            }
            break;
        case 1:
            mc->step = 0;
            mc->result = MC_BROKEN;
            break;
        }
        break;
    }
    mc_act_return(mc);
}

/* McActFormatSet: memory card job, format set.
   Starts job 5: format the card in port. Runs when you answer Yes to "format this memory card?" on the save screens
   and the network screens.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
void McActFormatSet(s32 port) {
    MemcardWork.port = port;
    MemcardWork.step = 0;
    MemcardWork.job = 5;
    MemcardWork.result = -1;
    MemcardWork.writing = 1;
    MemcardWork.sub = 0;
}

/* Job 5: formats the card. The result: 0 done, MC_BROKEN when it failed. Runs every frame while "Formatting" shows.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
void mc_act_format(McJob *mc) {
    switch (mc->step) {
    case 0:
        switch (mc_format(mc)) {
        case 0:
            mc->result = 0;
            break;
        case 1:
            mc->result = MC_BROKEN;
            break;
        }
        break;
    }
    mc_act_return(mc);
}

/* Job 6: unformats the card. The result: 0 done, MC_BROKEN when it failed. Nothing in the game starts this job (no
   function sets job 6): it is left over from Capcom's shared card code.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
void mc_act_unformat(McJob *mc) {
    switch (mc->step) {
    case 0:
        switch (mc_unformat(mc)) {
        case 0:
            mc->result = 0;
            break;
        case 1:
            mc->result = MC_BROKEN;
            break;
        }
        break;
    }
    mc_act_return(mc);
}

/* Job 7: deletes a save: checks the card, finds the save's file and deletes its folder. Nothing in the game starts it.
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x003E0370
void mc_act_delete(McJob *mc) {
    switch (mc->step) {
    case 0:
        /* Step 0: is there a formatted card? */
        switch (mc_check_card(mc)) {
        case 0:
            mc->result = MC_NO_CARD;
            break;
        case 3:
            mc->result = MC_UNFORMATTED;
            break;
        case 1:
        case 2:
            mc->step++;
            break;
        }
        break;
    case 1:
        /* Step 1: is the save there? */
        switch (mc_check_file(mc)) {
        case 0:
            mc->step++;
            break;
        case 1:
            mc->step = 0;
            mc->result = MC_NO_SAVE;
            break;
        case 2:
            mc->step = 0;
            mc->result = MC_NO_CARD;
            break;
        case 3:
            mc->step = 0;
            mc->result = MC_BROKEN;
            break;
        }
        break;
    case 2:
        /* Step 2: delete its folder. */
        switch (mc_delete_dir(mc)) {
        case 0:
            mc->step = 0;
            mc->result = 0;
            break;
        case 1:
            mc->step = 0;
            mc->result = MC_BROKEN;
            break;
        }
        break;
    }
    mc_act_return(mc);
}

/* Job 8: deletes the save's folder. The result: 0 done, MC_BROKEN when it failed. Nothing in the game starts this job
   (no function sets job 8).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
void mc_act_remove(McJob *mc) {
    switch (mc->step) {
    case 0:
        switch (mc_delete_dir(mc)) {
        case 0:
            mc->result = 0;
            break;
        case 1:
            mc->result = MC_BROKEN;
            break;
        }
        break;
    }
    mc_act_return(mc);
}

/* McActListSet: memory card job, list set.
   Starts job 9: list the directory dir of the card in port into buf. Runs when the network settings screens look for
   the network settings file on a card (Yn_McGmfileCheck, yn_mc_ynfile_check).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
void McActListSet(s32 port, char *dir, s32 buf) {
    MemcardWork.step = 0;
    MemcardWork.sub = 0;
    MemcardWork.port = port;
    MemcardWork.job = 9;
    MemcardWork.result = -1;
    sprintf(MemcardWork.path, gCardDirPatternFmt, dir);
    MemcardWork.buf = buf;
}

/* Job 9: lists a folder once the card is there. The result: how many entries it has; or MC_NO_CARD, MC_UNFORMATTED,
   MC_NO_SAVE (no such entry), MC_BAD_SAVE (no such folder) or MC_BROKEN. Runs every frame while the network settings
   screen checks the card.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
void mc_act_list(McJob *mc) {
    switch (mc->step) {
    case 0:
        /* Step 0: is there a formatted card? */
        switch (mc_check_card(mc)) {
        case 0:
            mc->result = MC_NO_CARD;
            break;
        case 3:
            mc->result = MC_UNFORMATTED;
            break;
        case 1:
        case 2:
            mc->step++;
            break;
        }
        break;
    case 1:
        /* Step 1: list the folder; a failure becomes a job result. */
        switch (mc_get_dir(mc)) {
        case 0:
            mc->step = 0;
            mc->result = mc->count;
            break;
        case 1:
            mc->step = 0;
            /* 0x13 (19) is the card library's answer when the card was pulled out. */
            switch ((u16)mc->mcResult) {
            case 0x13:
                mc->result = MC_NO_CARD;
                break;
            case MC2_NO_ENTRY:
                mc->result = MC_NO_SAVE;
                break;
            case MC2_NO_DIR:
                mc->result = MC_BAD_SAVE;
                break;
            default:
                mc->result = MC_BROKEN;
                break;
            }
            break;
        }
        break;
    }
    mc_act_return(mc);
}

/* McActResult: memory card job, result.
   Returns the result code of the current memory card job (-1 while it runs). Every card screen asks it each frame to
   know when to show the next message.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
// src: MH1-SYM 0x00280CF0
s32 McActResult(void) {
    return MemcardWork.result;
}

/* The state of the card in a port: 0 none, 1 ok, 2 just put in, 3 unformatted. The card screens ask it to choose
   between "no memory card" and the next step.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1-SYM 0x00280D00
s32 McActConChk(s32 port) {
    return MemcardWork.card[port];
}

/* McActNewClr: memory card job, clear new.
   Forgets which ports had a card put in. Runs when a card screen starts, so only cards put in after that count.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
// src: MH1-SYM 0x00280D20
void McActNewClr(void) {
    MemcardWork.newCards = 0;
}

/* Answers non-zero when a card was put into port since McActNewClr, else 0. The automatic save asks it so that a
   swapped card is checked again first (SaveScreen_AutomaticSave).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: File 1 only.
   Versions: Japanese. */
// src: MH2 0x003E0720
// src: MH1-SYM 0x00280D30
s32 McActNewChk(s32 port) {
    return MemcardWork.newCards & (1 << port);
}

/* Works out how much card room the save needs and keeps it in the layout. First, when pack is given (a packed file: a
   number the code skips, then the count of files, then a place and size for each file), it takes the files' places
   and sizes from it. Room: each file's size in 1 KB clusters, one more for every two files, and two for the folder.
   Returns the total. Runs before a save, to tell you how much room it needs (measure_save_size and the card screens).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 compute_card_clusters_needed(s32 *pack) {
    s32 blocks;
    s32 base;
    s32 i;
    s32 n;
    SaveDesc *d = mc_file_tbl[MemcardWork.layout];

    /* Take the files' places and sizes from the pack. */
    if (pack != NULL) {
        n = pack[1];
        base = (s32)pack;
        pack += 2;
#ifdef VERSION_F2   /* File 2 places save files 0 to 3 from the pack, File 1 files 1 to 4 */
        for (i = 0; i < 4; i++) {
            if (n <= 0) {
                break;
            }
            if (d->files[i].used) {
                n--;
                d->files[i].data = pack[0];
                d->files[i].data += base;
                d->files[i].size = pack[1];
                pack += 2;
            }
        }
#else
        for (i = 1; i <= 4; i++) {
            if (n <= 0) {
                break;
            }
            if (d->files[i].used) {
                n--;
                d->files[i].data = pack[0];
                d->files[i].data += base;
                d->files[i].size = pack[1];
                pack += 2;
            }
        }
#endif
    }
    n = 0;
    /* Add up the room. */
    blocks = 0;
    for (i = 0; i < SAVE_FILES; i++) {
        if (d->files[i].used) {
            blocks += (d->files[i].size + 1023) / 1024;
            n++;
        }
    }
    blocks += (n + 1) / 2;
    return d->blocks = blocks + 2;
}

/* Fills in the save's icon file (icon.sys: what the PS2's own card screen shows for the save): its title, the icon
   models' file names, and the icon's background and lights. Only when the layout uses file 4. File 1 fills the icon
   file in file 4's memory, File 2 in file 0's. Runs at the start of every save (mc_act_save).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void fill_card_icon_sys(McJob *mc) {
    McIconSys *icon;
    SaveDesc *d = mc_file_tbl[mc->layout];

    if (d->files[4].used != 0) {
#ifdef VERSION_F2
        icon = (McIconSys *)d->files[0].data;
#else
        icon = (McIconSys *)d->files[4].data;
#endif
        icon->nlOffset = strlen(d->title);
        sprintf(icon->title, gTwoTextsFmt, d->title, d->title2);
        strcpy(icon->view, d->files[1].name);
        strcpy(icon->copy, d->files[2].name);
        strcpy(icon->del, d->files[3].name);
        switch (mc->layout) {
        case 0:
            memcpy(icon->lightDir, gIconLightDirs, sizeof(icon->lightDir));
            memcpy(icon->lightColor, gIconLightColours, sizeof(icon->lightColor));
            memcpy(icon->lightAmbient, gIconAmbient, sizeof(icon->lightAmbient));
            break;
        case 1:
            icon->trans = 0x40;     /* how see-through the icon's background is: 64 of 128, half */
            memcpy(icon->bgColor, gIconBgColours2, sizeof(icon->bgColor));
            memcpy(icon->lightDir, gIconLightDirs2, sizeof(icon->lightDir));
            memcpy(icon->lightColor, gIconLightColours2, sizeof(icon->lightColor));
            memcpy(icon->lightAmbient, gIconAmbient2, sizeof(icon->lightAmbient));
            break;
        }
    }
}

/* Closes the game's link to each memory card port (a "socket" in Sony's card library, sceMc2) and shuts the library
   down. Runs just before File 2 leaves for the network settings program on the disc (yn_scecom_reboot).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void close_card_sockets(void) {
    McJob *mc = &MemcardWork;
    s32 i;

    for (i = 0; i < mc->ports; i++) {
        sceMc2DeleteSocket(gCardSockets[i]);
    }
    sceMc2End();
}


f32 gIconLightDirs[3][4] = {
    { -1.0f, 1.0f, -1.0f, 0.0f },
    { 1.0f, 1.0f, -1.0f, 0.0f },
    { 0.0f, -1.0f, 1.0f, 0.0f },
};

f32 gIconLightColours[3][4] = {
    { 0.3f, 0.35f, 0.4f, 0.0f },
    { 0.1f, 0.1f, 0.1f, 0.0f },
    { 0.02f, 0.02f, 0.02f, 0.0f },
};

f32 gIconAmbient[4] = { 0.2f, 0.2f, 0.2f, 0.0f };

s32 gIconBgColours2[4][4] = {
    { 128, 0, 0, 0 },
    { 0, 128, 0, 0 },
    { 0, 0, 128, 0 },
    { 128, 128, 128, 0 },
};

f32 gIconLightDirs2[3][4] = {
    { 0.5f, 0.5f, 0.5f, 0.0f },
    { 0.0f, -0.4f, -0.1f, 0.0f },
    { -0.5f, -0.5f, 0.5f, 0.0f },
};

f32 gIconLightColours2[3][4] = {
    { 0.48f, 0.48f, 0.03f, 0.0f },
    { 0.5f, 0.33f, 0.2f, 0.0f },
    { 0.14f, 0.14f, 0.38f, 0.0f },
};

f32 gIconAmbient2[4] = { 0.5f, 0.5f, 0.5f, 0.0f };

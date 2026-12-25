// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > iopnotify.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/iopnotify.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names; where Outbreak's name
   differs, a #define line near the top swaps it in. The donor file's other parts are only declared here (named, without
   their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/libkernl/eekernel_gp.h"
#include "sdk/libkernl.h"
#include "cri/string_2.h"

#define SCE_SIF_SYSTEM_NOTIFY 0x80000000
#define SYSTEM_NOTIFY_SLOTS 32
#define SCE_EINVAL 105

#define KE_EINVAL (0x80000000 | SCE_EINVAL)

typedef void (*NotifyHandler)(void *arg, void *data);

typedef struct {
    NotifyHandler func;
    void *data;
    void *gp;
    int pad;
} NotifyEntry;

extern NotifyEntry *rebootNotifyTable;
extern unsigned int rebootNotifyCount;
extern NotifyEntry rebootNotifySysTable[SYSTEM_NOTIFY_SLOTS];


/* Empties the list of functions to call when the second processor is restarted. Runs once at start-up.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/iopnotify.c sceSifInitRebootNotify
void sceSifInitRebootNotify(void) {
    rebootNotifyTable = 0;
    rebootNotifyCount = 0;
    memset(rebootNotifySysTable, 0, sizeof(rebootNotifySysTable));
}


/* Gives the library a table to hold the game's own "the second processor restarted" functions. In: `table`; `count`,
   how many it holds. Out: the table used before.
   Name: Sony's, from Monster Hunter's symbol list.
   No code in either game calls it.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/iopnotify.c sceSifSetRebootNotifyBuffer
NotifyEntry *sceSifSetRebootNotifyBuffer(NotifyEntry *table, int count) {
    int intr;
    NotifyEntry *old;
    /* With interruptions off, swap the table in and clear it. */
    intr = DIntr();
    old = rebootNotifyTable;
    rebootNotifyTable = table;
    rebootNotifyCount = count;
    memset(table, 0, count << 4); /* 16 bytes for each entry */
    if (intr) EIntr();
    return old;
}


/* Registers a function to call when the second processor is restarted. A library uses it to reconnect to its driver
   afterwards. In: `index`, which slot (Sony's own slots have 0x80000000 added to the number); `func`; `data`, a
   value handed to it. Out: 0, or an error number for a slot out of range.
   Name: Sony's, from Monster Hunter's symbol list.
   No code in either game calls it.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/iopnotify.c sceSifAddRebootNotifyHandler
int sceSifAddRebootNotifyHandler(unsigned int index, NotifyHandler func, void *data) {
    NotifyEntry *table;
    unsigned int count;
    int intr;
    /* Step 1. Pick the table: Sony's own or the game's. */
    if ((int)index < 0) {
        index &= ~SCE_SIF_SYSTEM_NOTIFY;
        table = rebootNotifySysTable;
        count = SYSTEM_NOTIFY_SLOTS;
    } else {
        table = rebootNotifyTable;
        count = rebootNotifyCount;
    }
    /* Step 2. Refuse a slot beyond the table's end. */
    /* A slot past the end: the "bad input" error, with 0x80000000 added (the remove call answers the same error as a
       negative number instead). */
    if (index >= count) return KE_EINVAL;
    /* Step 3. With interruptions off, store the function, its value and the caller's data place (the value each part
       of the program needs in place to find its own data). */
    intr = DIntr();
    table[index].func = func;
    table[index].data = data;
    table[index].gp = GetGp();
    if (intr) EIntr();
    return 0;
}


/* Removes a function registered with sceSifAddRebootNotifyHandler. In: `index`, the slot. Out: 0, or an error number
   for a slot out of range.
   Name: Sony's, from Monster Hunter's symbol list.
   No code in either game calls it.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/iopnotify.c sceSifRemoveRebootNotifyHandler
int sceSifRemoveRebootNotifyHandler(unsigned int index) {
    NotifyEntry *table;
    unsigned int count;
    /* Pick the table: Sony's own or the game's. */
    if ((int)index < 0) {
        index &= ~SCE_SIF_SYSTEM_NOTIFY;
        table = rebootNotifySysTable;
        count = SYSTEM_NOTIFY_SLOTS;
    } else {
        table = rebootNotifyTable;
        count = rebootNotifyCount;
    }
    /* A slot past the end: the "bad input" error as a negative number (the add call answers it with 0x80000000 added
       instead). */
    if (index >= count) return -SCE_EINVAL;
    table[index].func = 0;
    return 0;
}


/* Calls every registered "the second processor restarted" function. In: `system`, non-zero for Sony's own table, 0 for
   the game's; `arg`, a value handed to each function (0 before the restart, 1 after).
   Name: Sony's, from Monster Hunter's symbol list.
   sceSifResetIop calls it just before the second processor restarts, and sceSifSyncIop just after (the game restarts it
   once at start-up).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/iopnotify.c sceSifExecNotifyHandler
void sceSifExecNotifyHandler(int system, void *arg) {
    NotifyEntry *entry;
    int count;
    int i;
    void *savedGp;
    /* Step 1. Pick the table. */
    if (system) {
        entry = rebootNotifySysTable;
        count = SYSTEM_NOTIFY_SLOTS;
    } else {
        entry = rebootNotifyTable;
        count = rebootNotifyCount;
    }
    /* Step 2. Call each function that is set, with its own data place (the value its part of the program needs to
       find its data) in place. Put the caller's own back at the end. */
    savedGp = GetGp();
    for (i = 0; i < count; i++) {
        if (entry[i].func) {
            SetGp(entry[i].gp);
            entry[i].func(arg, entry[i].data);
        }
    }
    SetGp(savedGp);
}

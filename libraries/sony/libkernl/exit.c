// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > exit.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/exit.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names; where Outbreak's name
   differs, a #define line near the top swaps it in. The donor file's other parts are only declared here (named, without
   their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define kCopy copy_bytes_forward_for_original_exec_argument_service
#define setup SetSyscall_kernel_wrapper_candidate_0011D860

#include "sdk/libkernl.h"
#include "cri/string_2.h"

#define EXEC_ARG_SLOTS 16
#define EXEC_ARGC_MAX (EXEC_ARG_SLOTS - 1)

int _ExecPS2(void *entry, void *gp, int argc, char **argv);
void _LoadExecPS2(const char *filename, int argc, char **argv);
void _Exit(int status);
void _ExecOSD(int argc, char **argv);

extern SyscallEntry SysEntry_exit;

int Copy_kernel_wrapper_candidate_0011D820(void *dst, const void *src, int size);


/* Copies a block of memory one byte at a time. It is made to run inside the console's built-in program, where the
   ordinary copy functions cannot be called. In: `dst`, to; `src`, from; `size`, how many bytes. Out: 0.
   Name: Sony's, from Capcom Fighting Evolution's symbol list.
   Games: Both games; File 2 also has its own copy in libkernl_8_f2.c.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/exit.c kCopy
int kCopy(unsigned char *dst, unsigned char *src, unsigned int size) {
    unsigned int i;
    for (i = 0; i < size; i++) {
        *dst++ = *src++;
    }
    return 0;
}

void setup(int number, void *handler);


/* Writes a program's name and its start-up words into the area where the console's built-in program expects them,
   before the game hands over to another program.
   In: `filename`, the program; `argc`, `argv`, the words. Out: the copied name.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/exit.c SetArg
char *SetArg(const char *filename, int argc, char **argv) {
    char **slot = (char **)_kExecArg;
    char *data = (char *)(slot + EXEC_ARG_SLOTS);
    char *strings = data;
    int length;
    int i;
    /* Step 1. Install the small routine that lets this code write into the built-in program's memory. */
    setup(SysEntry_exit.number, SysEntry_exit.handler);
    /* Step 2. Keep no more words than there is room for. */
    if (argc > EXEC_ARGC_MAX) argc = EXEC_ARGC_MAX;
    /* Step 3. The area starts with a list of addresses, then the texts. Write the name's address, then the name. */
    /* An address takes 4 bytes. */
    Copy_kernel_wrapper_candidate_0011D820(slot, &data, 4);
    slot++;
    length = strlen(filename) + 1;
    Copy_kernel_wrapper_candidate_0011D820(data, filename, length);
    data += length;
    /* Step 4. Do the same for each word. */
    for (i = 0; i < argc; i++) {
        Copy_kernel_wrapper_candidate_0011D820(slot, &data, 4);
        slot++;
        length = strlen(argv[i]) + 1;
        Copy_kernel_wrapper_candidate_0011D820(data, argv[i], length);
        data += length;
    }
    return strings;
}


/* Puts the processor's memory map (its table of which addresses lead to which memory, the TLB; InitTLB is the
   console's call that resets it) back to its start-up state, the last step before the game hands the console to
   another program.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/exit.c TerminateLibrary
void TerminateLibrary(void) {
    InitTLB();
}


extern char D_0021A8D0[]; /* an empty text: the program name SetArg stores when none is given */

/* Starts another program that is already in memory, in place of this one. In: `entry`, where it starts; `gp`, its data
   place ($gp, the setting its code uses to find its own data); `argc`, `argv`, its start-up words. Out: the
   console's result if the hand-over fails.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/exit.c ExecPS2
int ExecPS2(void *entry, void *gp, int argc, char **argv) {
    int result;
    /* Store the start-up words, reset the memory map, and ask the console to switch. */
    SetArg(D_0021A8D0 /* "" */, argc, argv);
    TerminateLibrary();
    result = _ExecPS2(entry, gp, argc, (char **)(_kExecArg + 4)); /* + 4: past the name's address */
    return result;
}


/* Loads another program from the disc and runs it in place of this one. It does not return. In: `filename`, the
   program; `argc`, `argv`, its start-up words.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/exit.c LoadExecPS2
void LoadExecPS2(const char *filename, int argc, char **argv) {
    /* Store the name and start-up words, reset the memory map, and ask the console to load and switch. */
    char *name = SetArg(filename, argc, argv);
    TerminateLibrary();
    _LoadExecPS2(name, argc, (char **)(_kExecArg + 4)); /* + 4: past the name's address */
}


/* Ends the program and returns to the console's own start screen. In: `status`, a number saying how it ended.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games; File 2 also has its own copy in libkernl_9_f2.c.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/exit.c Exit
void Exit(int status) {
    TerminateLibrary();
    _Exit(status);
}


extern char D_0021A8D0[];

/* Ends the program and starts the console's own menu. In: `argc`, `argv`, words for the menu.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/exit.c ExecOSD
void ExecOSD(int argc, char **argv) {
    SetArg(D_0021A8D0 /* "" */, argc, argv);
    TerminateLibrary();
    _ExecOSD(argc, (char **)(_kExecArg + 4)); /* + 4: past the name's address */
}

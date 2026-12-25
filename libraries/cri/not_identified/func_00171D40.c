// cc: ee-gcc2.96 -O2 -G0 -g
/* BOTH GAMES | libraries > cri > not identified > func_00171D40.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/middleware/cri/htci/sfmpvp_ConsumePsc.c.
   The functions below compile to the same bytes as Outbreak's. The code uses Outbreak's names for them.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "http/types_5.h"
char * func_001C7F58__as_strcpy(char *, const char *) __asm__("strcpy");
extern char *func_001C7F58__as_strcpy(char *, const char *);
typedef struct {
    s8 first;
    s8 second;
} PathPrefix;
extern PathPrefix htci_root_dir;
extern PathPrefix D_0021EDD0;



/* Sets the starting folder the developer's-computer device (htci, which reads files over the development kit's cable
   instead of from the disc) puts in front of file names: when the folder does not start with a slash, a slash goes
   first, then the folder is copied in. No folder leaves it empty. It is the same job as dvCiSetRootDir does for the
   disc device. Runs when the sound library sets up reading from the developer's computer (ADXPS2_SetupHostFs,
   ADXPS2_SetRdModeHost) and when that device is first asked for (htCiGetInterface).

   @bug (a fault in the original game's code): the folder is copied over the start of the text (strcpy, "copy this
   text"), so the slash put first is lost at once; dvCiSetRootDir adds the folder after it instead (strcat, "add this
   text on the end"). Players never meet it: this device is only used on a development kit.

   Pro Evolution Soccer 6's decomp calls the same code sfmpvp_ConsumePsc, a movie name that does not fit this code.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: PES6 src/middleware/cri/htci/sfmpvp_ConsumePsc.c sfmpvp_ConsumePsc (PES6's name for the same code)
void htCiSetRootDir(s8 *path) {
    if (path == 0) {
        htci_root_dir.first = 0;
    } else {
        if (((*path) != '/') && ((*path) != '\\'))
            htci_root_dir = D_0021EDD0; /* D_0021EDD0: a slash and a closing zero */
        else
            htci_root_dir.first = 0;
        func_001C7F58__as_strcpy((char *)(&htci_root_dir), (const char *)path);
    }
}

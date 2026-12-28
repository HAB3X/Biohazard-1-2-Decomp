/* FILE 1 ONLY | engine > text > browser_texts_f1.c */
/* Short texts and lists of the online program's web browser. File 1 keeps them in the main program because they are
   small; the longer ones are in src/online/lobby/web_pages.
   Games: File 1 only.
   Versions: Japanese. */
#include "common.h"
#include "browser_texts_f1_decls.h"

/* The status bar's labels: "address" and "link". */
char *gStatusBarLabels[2] = { D_005E2568, D_0023B5B8 };

/* Texts of the login dialog (two line ends) and of the registration dialog: yes, no, back. */
char D_0023B5C8[] = "\n";
char D_0023B5CC[] = "\n";
char D_0023B5D0[] = "\202\315\202\242";   /* はい: yes */
char D_0023B5D8[] = "\202\242\202\242\202\246";   /* いいえ: no */
char D_0023B5E0[] = "\226\337\202\351";   /* 戻る: back */

/* The network error dialog's texts: the message and the "OK" button. */
char *gNetErrorDialogTexts[2] = { D_005E2F60, D_0023B5E8 };

/* The start of an address the browser refuses: "javascript:". */
char *gUrlSchemeList[1] = { D_005F3628 };

/* The characters a page writes as a code, in the order of gEntityNames (entities_in_text.c). */
char gEntityChars[] = "<>\"& ";

/* FILE 1 JP/US ONLY | online > lobby > web pages > loading and cache > browser_dialog_tables_f1.c */
/* File 1's browser: the words of its menu and of its login, registration and connection dialogs. BsStrtblGet
   (browser_memory.c) answers them by table and number. The shortest texts and two small lists are in the main program
   (browser_texts_f1.c).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */

#include "common.h"
#include "browser_dialog_tables_f1_decls.h"

/* The browser's menu labels: reload, leave the network, exit. The fourth text, "address", is the status bar's. */
char D_005E2538[] = " \215\304\223\307\202\335\215\236\202\335";
char D_005E2548[] = " \203l\203b\203g\217I\227\271";
char D_005E2558[] = "  \202d\202w\202h\202s";
char D_005E2568[] = "\203A\203h\203\214\203X";

char *gBrowserMenuLabels[3] = {
    D_005E2538, D_005E2548, D_005E2558,
};

/* "A communication error happened. Please connect again." */
char D_005E2F60[] =
    "\201@ \222\312\220M\203G\203\211\201[\202\252\224\255\220\266\202\265\202\334\202\265\202\275\n"
    "\202\340\202\244\210\352\223x\220\332\221\261\202\265"
    "\202\310\202\250\202\265\202\304\202\255\202\276\202\263\202\242\n";

/* The login dialog's texts. */
char *gLoginDialogTexts[11] = {
    D_005E2590, D_0023B5C8, D_0023B5CC, D_005E2720, D_005E27E0,
    D_005E2910, D_005E2990, D_005E2A10, D_005E2B00, D_005E2B50,
    D_005E2BA0,
};

/* The registration dialog's texts. */
char *gRegisterDialogTexts[7] = {
    D_005E2E60, D_0023B5D0, D_0023B5D8, D_005E2E80, D_0023B5E0,
    D_005E2EA0, D_005E2ED0,
};

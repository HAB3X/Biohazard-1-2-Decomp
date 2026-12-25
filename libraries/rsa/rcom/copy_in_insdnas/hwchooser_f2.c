// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > hwchooser_f2.c */
/* INSDNAS.BIN, File 2's DNAS installer: the game's own copy of RSA's CountAmList, the hardware chooser's counting
   step (see bsafe_hwchooser.c for what a hardware list is). The DNAS check (Sony's disc and network check, run
   before File 2 goes online) carries it in its crypto library; the player sees only the check's progress. Words such
   as hardware chooser are explained in libraries/README.md and bsafe_hwchooser.c.
   Games: File 2 only.
   Versions: Japanese. */

#define CountAmList func_006C3280

#include "rcom/hwchooser.h"

/* Counts how many places a hardware list needs. It walks the template list up to its closing entry and counts the
   device entries. Out: 0 when there are none (the device has nothing to add), and also 0 when the software list
   already ends with a closing entry (it is itself a hardware list, which cannot be nested). Otherwise: the
   template's entries, plus one place for each device version, plus 2 (the closing entry and the end mark); *pCount
   gets the number of software entries. Runs during the DNAS check only if a hardware chooser is built; the game
   builds none.
   Name: RSA's, from the RCOM source in open-bn (the game's lists know it as func_006C3280).
   Games: File 2 only.
   Versions: Japanese. */
// src: OPENBN ref/rcom-1.1.0 CountAmList
int CountAmList(HwAlgorithmMethod **templateList, HwAlgorithmMethod **softwareList, HwChooserObj *obj, int *pCount)
{
    int n;
    int i;
    HwAlgorithmMethod *e;

    i = 0;
    n = 0;
    /* Count the device entries (n) and the template's entries before its closing entry (i). */
    while ((e = templateList[i]) != 0) {
        if (e->am.algorithmInfoType == (B_AlgorithmInfoType *)obj)
            n++;
        if (e->am.algorithmInfoType == &AM_FAUX_AIT)
            break;
        i++;
    }
    if (n == 0)
        return 0;
    /* Places: template entries + device versions + the closing entry and the end mark. */
    n += i + 2;

    i = 0;
    /* Count the software entries; a software list that ends with a closing entry gives 0. */
    if (softwareList != 0) {
        while (softwareList[i] != 0)
            i++;
        if (softwareList[i - 1]->am.algorithmInfoType == &AM_FAUX_AIT)
            return 0;
    }
    *pCount = i;
    return n;
}

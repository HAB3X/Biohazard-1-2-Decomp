// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > hwchooser.c */
/* netdnas: a helper of the hardware chooser in RSA's scrambling library (the code is the library's own, as open-bn has
   it). A chooser is the list of ways of doing each scrambler's sums that the library picks from when a job starts; the
   hardware chooser adds the ways a piece of hardware offers to the program's own (software) list. A stand-in entry
   (AM_FAUX_AIT) marks where the hardware's entries go. The words these comments use are explained in
   libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#define CountAmList func_007228A8
#define AM_FAUX_AIT D_0075A9E0

#ifdef VERSION_F2
/* File 2's lists name these routines after File 2's addresses. */
#define D_0075A9E0 f2_D_00746780
#endif

#include "rcom/hwchooser.h"

// src: OPENBN ref/rcom-1.1.0 CountAmList
/* Works out how many places a combined list needs. It counts the template list's entries that belong to the given
   hardware, up to the stand-in entry; when there are none, it gives 0 (the hardware adds nothing). Otherwise it gives
   the hardware's entries plus the template entries looked at plus 2, and puts the length of the program's own list in
   the caller's count. It also gives 0 when the program's own list already ends with the stand-in entry (it was combined
   before). Out: the number of places, or 0.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int CountAmList(HwAlgorithmMethod **templateList, HwAlgorithmMethod **softwareList, HwChooserObj *obj, int *pCount)
{
    int n;
    int i;
    HwAlgorithmMethod *e;

    i = 0;
    n = 0;
    while ((e = templateList[i]) != 0) {
        if (e->am.algorithmInfoType == (B_AlgorithmInfoType *)obj)
            n++;
        if (e->am.algorithmInfoType == &AM_FAUX_AIT)
            break;
        i++;
    }
    if (n == 0)
        return 0;
    n += i + 2;

    i = 0;
    if (softwareList != 0) {
        while (softwareList[i] != 0)
            i++;
        if (softwareList[i - 1]->am.algorithmInfoType == &AM_FAUX_AIT)
            return 0;
    }
    *pCount = i;
    return n;
}

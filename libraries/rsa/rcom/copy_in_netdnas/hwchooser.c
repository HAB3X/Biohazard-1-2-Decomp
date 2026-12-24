// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > hwchooser.c */
/* netdnas: the hardware chooser's helper that counts the entries of the method list a chooser object adds.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#define CountAmList func_007228A8
#define AM_FAUX_AIT D_0075A9E0

#ifdef VERSION_F2
/* File 2's lists name these routines after File 2's addresses. */
#define D_0075A9E0 f2_D_00746780
#endif

#include "rcom/hwchooser.h"

// src: OPENBN ref/rcom-1.1.0 CountAmList
/* Counts how many places a hardware list needs; 0 when the device has nothing to add.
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

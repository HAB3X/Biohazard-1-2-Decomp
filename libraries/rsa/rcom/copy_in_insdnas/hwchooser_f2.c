// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > hwchooser_f2.c */
/* insdnas: the hardware chooser's helper that counts the entries of the method list a chooser object adds.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

#define CountAmList func_006C3280

/* File 2's lists name this table after File 2's address. */
#define D_0075A9E0 f2_D_00746780

#include "rcom/hwchooser.h"

// src: OPENBN ref/rcom-1.1.0 CountAmList
/* Counts how many places a hardware list needs; 0 when the device has nothing to add.
   Games: File 2 only.
   Versions: Japanese. */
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

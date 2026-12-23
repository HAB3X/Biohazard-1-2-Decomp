/* BOTH GAMES | offline mode > single_messages.c */
/* Debug labels for offline play and the format strings on the results screen. */
#include "common.h"

char gSingleStarsMsg[] = "***";
char D_0083B118[] = "RO %d";
char D_0083B188[] = "S- %d";

#ifdef VERSION_F2
/* File 2 only. */
char gResultsNumberSpaceFmt[] = "%d ";
/* File 2 only. */
char gResultsNamePercentFullWidthFmt[] = "%s    %3d\x81\x93";
/* File 2 only. */
char gResultsNamePercentFmt[] = "%s    %3d%%";
#else
/* File 1 only. */
char D_0083B5E8[] = "RESULTPOINT";
/* File 1 only. */
char D_0083B6F8[] = "/";
/* File 1 only. */
char D_0083B710[] = "%d";
#endif

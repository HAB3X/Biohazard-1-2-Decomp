/* FILE 2 ONLY | include > menu_screens_f2.h */
#ifndef MENU_SCREENS_F2_H
#define MENU_SCREENS_F2_H

/* The pages of the online lobby that menu_screens_f2.c builds for File 2's other screens. */

#include "common.h"

/* The front end's work as File 2's own screens read it (netwk_f2.h). */
typedef struct NetF2Work NetF2Work;

void RoomMembers_BuildSummaryPage(NetF2Work *w);
void RoomMembers_BuildDetailPage(NetF2Work *w);
void MatchDetails_BuildF2(NetF2Work *w);

#endif

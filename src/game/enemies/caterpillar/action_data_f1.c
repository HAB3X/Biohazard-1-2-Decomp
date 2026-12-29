/* FILE 1 ONLY | game > enemies > caterpillar > action_data_f1.c */
/* The giant caterpillar's choice tables, File 1: its motion chains, and the tables it picks its next move from with
   a random number from 0 to 15 (so each entry is a 1 in 16 chance). */
#include "caterpillar.h"

/* The motion chains of action 1, step 1 (Caterpillar_PlayMotionChain): the motions of one row, one after the other;
   0xFF ends a row. Only rows 0 and 1 are ever picked. */
u8 gCaterpillarMotionChains[3][4] = {
    { 3, 2, 0xFF, 0xFF },
    { 1, 2, 0xFF, 0xFF },
    { 1, 3, 2, 0xFF },
};

/* The next step of action 1 (Caterpillar_ChooseMoveStep): 1 a chain of motions (6 in 16), 0 idle (4 in 16), 3
   wait-crawl-rest (6 in 16). */
u8 gCaterpillarMovePicks[16] = { 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 3, 3, 3, 3, 3, 3 };

/* One choice of what to do with a target. */
typedef struct {
    u8 action;
    u8 step;
    u8 unk2;    /* not used */
    u8 unkCE6;  /* copied to the caterpillar's unkCE6: 1 = it does not look for a target until the move ends */
} CatActionChoice;

/* With a target found (Caterpillar_ChooseAction): crawl at it (action 5) 8 in 16; a chain of motions 5 in 16 and
   idle 3 in 16 (action 1, without looking for a target). */
CatActionChoice gCaterpillarTargetPicks[16] = {
    { 5, 0, 0, 0 }, { 5, 0, 0, 0 }, { 5, 0, 0, 0 }, { 5, 0, 0, 0 },
    { 5, 0, 0, 0 }, { 5, 0, 0, 0 }, { 5, 0, 0, 0 }, { 5, 0, 0, 0 },
    { 1, 1, 0, 1 }, { 1, 1, 0, 1 }, { 1, 1, 0, 1 }, { 1, 1, 0, 1 },
    { 1, 1, 0, 1 }, { 1, 0, 0, 1 }, { 1, 0, 0, 1 }, { 1, 0, 0, 1 },
};

/* With the target close (Caterpillar_ChooseNearAction): spit (action 2) 10 in 16; a chain of motions 4 in 16 and
   idle 2 in 16. */
CatActionChoice gCaterpillarNearPicks[16] = {
    { 2, 0, 0, 0 }, { 2, 0, 0, 0 }, { 2, 0, 0, 0 }, { 2, 0, 0, 0 },
    { 2, 0, 0, 0 }, { 2, 0, 0, 0 }, { 2, 0, 0, 0 }, { 2, 0, 0, 0 },
    { 2, 0, 0, 0 }, { 2, 0, 0, 0 }, { 1, 1, 0, 1 }, { 1, 1, 0, 1 },
    { 1, 1, 0, 1 }, { 1, 1, 0, 1 }, { 1, 0, 0, 1 }, { 1, 0, 0, 1 },
};

/* The death rows (Caterpillar_DieAndShrink): the fall motion, the dead motion, and the quarter the row is for (0
   front, 1 one side, 2 behind, 3 the other side; row 4 is for a hit of strength 0). */
CatDeathRow gCaterpillarDeaths[5] = {
    { 12, 13, 0 },
    { 10, 11, 1 },
    { 6, 7, 2 },
    { 8, 9, 3 },
    { 12, 13, 4 },
};

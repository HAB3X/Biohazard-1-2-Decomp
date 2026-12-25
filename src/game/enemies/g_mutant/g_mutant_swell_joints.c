// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | game > enemies > g mutant > g_mutant_swell_joints.c */
/* The G mutant (enemy type 29): its flesh swells and shrinks, joint by joint, along the tracks of joint_scale.c.

   Games: Both games.
   Versions: Japanese. */

#include "g_mutant_actions.h"
#include "engine_maths_decls.h"

/* Moves one joint's swelling on by a frame and stretches its bone to match.

   What the player sees: lumps on the G mutant's body that swell and shrink on their own.
   When the game runs it: once a frame for each of its 22 swelling joints. In: t, the G mutant; no, the joint (0 to 21).
   Out: nothing.

   The pieces, by the joint's step number (stepIdx in its record):
     0  set up: its group of tracks and its bone, sizes back to normal, its own start delay
     1  wait out the delay; then take the first entry of each of its three tracks
     2  each frame, for each direction: grow or shrink a step towards the entry's size; when the entry's time is up,
        take the next entry (after the last, start the track again)
   After a hit (its "hit" mark, stopFlag, is set) the joint runs the hit set once in the same way: the fifth set of
   three tracks, which starts at track 12 of the track table (the code's "group 12"). Then it starts over from piece 0.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void GMutant_SwellJoint(Thing *t, u8 no) {
    GMutantModelView *model;
    s8 k;
    s8 j;

    /* Normal swelling. */
    if (gGMutantJointScales[no].stopFlag == 0) {
        switch (gGMutantJointScales[no].stepIdx) {
        case 0:
            gGMutantJointScales[no].stepIdx++;
            gGMutantJointScales[no].group = gGMutantScaleJoints[no].group;
            gGMutantJointScales[no].joint = gGMutantScaleJoints[no].joint;
            gGMutantJointScales[no].goal[0] = 1.0f;
            gGMutantJointScales[no].goal[1] = 1.0f;
            gGMutantJointScales[no].goal[2] = 1.0f;
            random_number(1); /* a random number is drawn and not used */
            gGMutantJointScales[no].frames[0] = gGMutantScaleDelays[no];
            return;
        case 1:
            if (--gGMutantJointScales[no].frames[0] > 0) {
                return;
            }
            gGMutantJointScales[no].stepIdx++;
            for (k = 0; k < 3; k++) {
                gGMutantJointScales[no].key[k] = D_006DF170[k + gGMutantJointScales[no].group];
                gGMutantJointScales[no].frames[k] = 1;
            }
            return;
        case 2:
            /* Each direction in turn. While the entry's time runs, add one frame's step. */
            for (j = 0; j < 3; j++) {
                if (--gGMutantJointScales[no].frames[j] > 0) {
                    switch (j) {
                    case 0:
                        gGMutantJointScales[no].scale[0] += gGMutantJointScales[no].change[0];
                        break;
                    case 1:
                        gGMutantJointScales[no].scale[1] += gGMutantJointScales[no].change[1];
                        break;
                    case 2:
                        gGMutantJointScales[no].scale[2] += gGMutantJointScales[no].change[2];
                        break;
                    }
                /* The entry's time is up: arrive at its size, take the next size and work out the step per frame. */
                } else {
                    gGMutantJointScales[no].frames[j] = gGMutantJointScales[no].key[j]->duration;
                    switch (j) {
                    case 0:
                        gGMutantJointScales[no].scale[0] = gGMutantJointScales[no].goal[0];
                        gGMutantJointScales[no].goal[0] = gGMutantJointScales[no].key[0]->scale;
                        gGMutantJointScales[no].change[0] =
                            gGMutantJointScales[no].key[0]->scale - gGMutantJointScales[no].scale[0];
                        gGMutantJointScales[no].change[0] /= gGMutantJointScales[no].key[0]->duration;
                        break;
                    case 1:
                        gGMutantJointScales[no].scale[1] = gGMutantJointScales[no].goal[1];
                        gGMutantJointScales[no].goal[1] = gGMutantJointScales[no].key[1]->scale;
                        gGMutantJointScales[no].change[1] =
                            gGMutantJointScales[no].key[1]->scale - gGMutantJointScales[no].scale[1];
                        gGMutantJointScales[no].change[1] /= gGMutantJointScales[no].key[1]->duration;
                        break;
                    case 2:
                        gGMutantJointScales[no].scale[2] = gGMutantJointScales[no].goal[2];
                        gGMutantJointScales[no].goal[2] = gGMutantJointScales[no].key[2]->scale;
                        gGMutantJointScales[no].change[2] =
                            gGMutantJointScales[no].key[2]->scale - gGMutantJointScales[no].scale[2];
                        gGMutantJointScales[no].change[2] /= gGMutantJointScales[no].key[2]->duration;
                        break;
                    }
                    /* the track's last entry: start the track again */
                    if (gGMutantJointScales[no].key[j]->last == -1) {
                        gGMutantJointScales[no].key[j] = D_006DF170[j + gGMutantJointScales[no].group];
                        break;
                    }
                    gGMutantJointScales[no].key[j]++;
                }
            }
            break;
        }
    /* After a hit: the hit set (group 12), once. */
    } else {
        switch (gGMutantJointScales[no].stepIdx) {
        case 0:
            gGMutantJointScales[no].stepIdx++;
            gGMutantJointScales[no].group = 12;
            gGMutantJointScales[no].joint = gGMutantScaleJoints[no].joint;
            gGMutantJointScales[no].goal[0] = 1.0f;
            gGMutantJointScales[no].goal[1] = 1.0f;
            gGMutantJointScales[no].goal[2] = 1.0f;
            gGMutantJointScales[no].frames[0] = 1;
            return;
        case 1:
            if (--gGMutantJointScales[no].frames[0] > 0) {
                return;
            }
            gGMutantJointScales[no].stepIdx++;
            for (k = 0; k < 3; k++) {
                gGMutantJointScales[no].key[k] = D_006DF170[k + gGMutantJointScales[no].group];
                gGMutantJointScales[no].frames[k] = 1;
            }
            return;
        case 2:
            for (j = 0; j < 3; j++) {
                if (--gGMutantJointScales[no].frames[j] > 0) {
                    switch (j) {
                    case 0:
                        gGMutantJointScales[no].scale[0] += gGMutantJointScales[no].change[0];
                        break;
                    case 1:
                        gGMutantJointScales[no].scale[1] += gGMutantJointScales[no].change[1];
                        break;
                    case 2:
                        gGMutantJointScales[no].scale[2] += gGMutantJointScales[no].change[2];
                        break;
                    }
                } else {
                    gGMutantJointScales[no].frames[j] = gGMutantJointScales[no].key[j]->duration;
                    switch (j) {
                    case 0:
                        gGMutantJointScales[no].scale[0] = gGMutantJointScales[no].goal[0];
                        gGMutantJointScales[no].goal[0] = gGMutantJointScales[no].key[0]->scale;
                        gGMutantJointScales[no].change[0] =
                            gGMutantJointScales[no].key[0]->scale - gGMutantJointScales[no].scale[0];
                        gGMutantJointScales[no].change[0] /= gGMutantJointScales[no].key[0]->duration;
                        break;
                    case 1:
                        gGMutantJointScales[no].scale[1] = gGMutantJointScales[no].goal[1];
                        gGMutantJointScales[no].goal[1] = gGMutantJointScales[no].key[1]->scale;
                        gGMutantJointScales[no].change[1] =
                            gGMutantJointScales[no].key[1]->scale - gGMutantJointScales[no].scale[1];
                        gGMutantJointScales[no].change[1] /= gGMutantJointScales[no].key[1]->duration;
                        break;
                    case 2:
                        gGMutantJointScales[no].scale[2] = gGMutantJointScales[no].goal[2];
                        gGMutantJointScales[no].goal[2] = gGMutantJointScales[no].key[2]->scale;
                        gGMutantJointScales[no].change[2] =
                            gGMutantJointScales[no].key[2]->scale - gGMutantJointScales[no].scale[2];
                        gGMutantJointScales[no].change[2] /= gGMutantJointScales[no].key[2]->duration;
                        break;
                    }
                    /* its last entry: back to normal swelling, from piece 0 */
                    if (gGMutantJointScales[no].key[j]->last == -1) {
                        gGMutantJointScales[no].stopFlag = 0;
                        gGMutantJointScales[no].stepIdx = 0;
                        break;
                    }
                    gGMutantJointScales[no].key[j]++;
                }
            }
            break;
        }
    }
    /* Stretch the joint's bone by the three sizes. */
    model = (GMutantModelView *)t->model;
    flmatScaleVector33(model->bones[gGMutantJointScales[no].joint]->local[0], gGMutantJointScales[no].scale);
}

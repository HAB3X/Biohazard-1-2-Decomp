// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | game > enemies > g mutant > g_mutant_swell_joints.c */
/* The G-Mutant's flesh: its joints swell and shrink along the tracks of joint_scale.c. */

#include "g_mutant_actions.h"
#include "engine_maths_decls.h"

/* Moves joint no's swelling on by a frame and scales its bone: it waits, takes the first key of its three tracks,
   then goes from key to key and round again. After a hit (stopFlag) it runs the hit's tracks once first.
   Both games. */
void GMutant_SwellJoint(Thing *t, u8 no) {
    GMutantModelView *model;
    s8 k;
    s8 j;

    if (gGMutantJointScales[no].stopFlag == 0) {
        switch (gGMutantJointScales[no].stepIdx) {
        case 0:
            gGMutantJointScales[no].stepIdx++;
            gGMutantJointScales[no].group = gGMutantScaleJoints[no].group;
            gGMutantJointScales[no].joint = gGMutantScaleJoints[no].joint;
            gGMutantJointScales[no].goal[0] = 1.0f;
            gGMutantJointScales[no].goal[1] = 1.0f;
            gGMutantJointScales[no].goal[2] = 1.0f;
            random_number(1);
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
                    if (gGMutantJointScales[no].key[j]->last == -1) {
                        gGMutantJointScales[no].key[j] = D_006DF170[j + gGMutantJointScales[no].group];
                        break;
                    }
                    gGMutantJointScales[no].key[j]++;
                }
            }
            break;
        }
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
    model = (GMutantModelView *)t->model;
    flmatScaleVector33(model->bones[gGMutantJointScales[no].joint]->local[0], gGMutantJointScales[no].scale);
}

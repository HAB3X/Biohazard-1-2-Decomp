/* BOTH GAMES | game > enemies > common update > paired_offsets.c */
/* Local offsets used to position a pair of actors during an action. */
#include "common.h"

/* The two branches each rotate their own forward offset about Y. */
Vec3 gLeechmanCatchOffset = { 0.0f, 0.0f, 35.0f };
Vec3 gLeechmanFallOffset = { 0.0f, 0.0f, 35.0f };

/* Each step transforms one of two joint offsets into world space. */
Vec3 gJawsCatchOffset = { -1.7f, 13.0f, 1.5f };
Vec3 gJawsHoldOffset = { -1.7f, 13.0f, 1.5f };
Vec3 gLeapingJawsCatchOffset = { -1.7f, 13.0f, 1.5f };
Vec3 gLeapingJawsHoldOffset = { -1.7f, 13.0f, 1.5f };

Vec3 D_006DD910[2] = {
    { 20.0f, 0.0f, 75.0f },
    { 50.0f, 0.0f, 70.0f },
};

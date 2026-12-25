/* FILE 1 ONLY | game > player > interaction_marker_f1.c */
/* Where a character stands for one room interaction, and where the pose shot is made. Positions are in game units.

   Games: File 1 only.
   Versions: Japanese. */

#include "actor_motion_step.h"
#include "interaction_marker_f1.h"

InteractionPositions gInteractionPositions = { {
    { 10035.0f, 1700.0f, 13540.0f },
    { 10220.0f, 1800.0f, 13525.0f },
} };

/* Where Job_SpawnPoseShot makes its pose shot. */
Vec3 gPoseShotPosition = { 11250.0f, 200.0f, 10000.0f };

/* The first time it runs, puts the character at one of two fixed spots (gInteractionPositions), facing a set way
   (gInteractionHeadings), and queues its reaction (gInteractionReactions: an animation the character plays). The
   first number the job was given when it was set up picks the spot: 10 the first, anything else the second.
   Runs as step 2 of the interaction job (File 1's list of job steps), every frame of that step; you see the
   character take its place for the interaction. Which room part uses it is not shown here. In: j, the job; o, the
   character. Out: nothing.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void InteractionJob_QueueMarker(Job *j, Character *o) {
    InteractionPositions markers = gInteractionPositions;
    MarkerPair heading = gInteractionHeadings;
    MarkerPair reaction = gInteractionReactions;
    s32 i;

    /* Only once per job: markerSet remembers that it was done. */
    if (j->markerSet == 0) {
        i = j->args[0] != 10;
        j->markerSet = 1;
        *(Vec3 *)o->standPos = markers.pos[i];
        o->standHeading = heading.value[i];
        Actor_QueueReaction(o, reaction.value[i]);
    }
}

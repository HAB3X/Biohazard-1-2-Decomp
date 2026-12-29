/* FILE 2 ONLY | game > enemies > zombie > type_45_door_data_f2.c */
/* Type 45 uses these local offsets when moving to the door and attacking. */
#include "type_45_door_spots_f2.h"

f32 D_0071CD40[3] = { 0.0f, 0.0f, -40.0f };
f32 D_0071CD50[3] = { 0.0f, 0.0f,   5.0f };
f32 D_0071CD60[3] = { 0.0f, 0.0f,  50.0f };
f32 D_0071CD70[3] = { 0.0f, 0.0f,   5.0f };

/* Where it goes in each room: kind 0, the door numbered `which`; kind 1, the pose of that number below. Room 26 is the
   last explicit entry. */
DoorSpot D_0071CD80[40] = {
    /* Rooms 0 to 7 */
    { 0, 0 }, { 0, 0 }, { 0,  0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 16 }, { 0,  0 },
    /* Rooms 8 to 15 */
    { 0, 0 }, { 0, 16 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0,  0 }, { 0, 16 },
    /* Rooms 16 to 23 */
    { 0, 0 }, { 0, 16 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0,  0 }, { 0,  0 },
    /* Rooms 24 to 26 */
    { 0, 0 }, { 0, 0 }, { 1, 0 },
};

DoorSpotPose D_0071CDD0[] = {
    { { 7980.0f, 1600.0f, 5395.0f }, 0x4000 },
};

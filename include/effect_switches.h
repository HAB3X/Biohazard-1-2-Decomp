/* BOTH GAMES | include > effect_switches.h */
#ifndef EFFECT_SWITCHES_H
#define EFFECT_SWITCHES_H

/* The switches of an effect, one bit each. */

/* How an effect's parts are placed (Obj250L.placeFlags; Eff_SampleChildTrack reads them). Effect_PlacePartByTrack reads
   only EFFECT_PLACE_SCALED. */
enum EffectPlaceFlag {
    EFFECT_PLACE_OFFSET = 1,        /* its place on the bone it rides (boneOfs) is added to each part's */
    EFFECT_PLACE_TURNED = 2,        /* its own angles are added to each part's */
    EFFECT_PLACE_SCALED = 4,        /* its size multiplies each part's place and size */
    EFFECT_PLACE_FULL_COLOUR = 8,   /* full colour, whatever the track says */
    EFFECT_PLACE_TO_CAMERA = 0x20,  /* its parts are drawn nearer the camera, by toCamera */
    EFFECT_PLACE_RANDOM_YAW = 0x80, /* faces a random way, picked on its first frame */
    EFFECT_PLACE_FADE = 0x100       /* its fade level multiplies each part's fade */
};

/* What a row of the effect table asks for (Obj250L.tableFlags keeps them while the effect runs). */
enum EffectTableFlag {
    EFFECT_TABLE_FOLLOW = 1,        /* follows its target's place and turn */
    EFFECT_TABLE_LOOP = 2,          /* starts again at the end of its life */
    EFFECT_TABLE_STAY = 4,          /* stays as it is at the end of its life */
    EFFECT_TABLE_TURNED = 8,        /* has a turn of its own; the starter sets it */
    EFFECT_TABLE_PLACE_ONLY = 0x10, /* starts at its target's place but not with its turn */
    EFFECT_TABLE_YAW = 0x20,        /* starts a quarter turn round */
    EFFECT_TABLE_YAW_PITCH = 0x40,  /* starts a quarter turn round and a quarter turn over */
    EFFECT_TABLE_OFFSET_ONLY = 0x80, /* its offset is added to its target's place without the target's turn */
    EFFECT_TABLE_REPEAT = 0x100,    /* is started again and again */
    EFFECT_TABLE_SLIDE = 0x200,     /* its pictures slide over its parts */
    EFFECT_TABLE_TO_CAMERA = 0x400, /* its parts are moved toward the camera */
    EFFECT_TABLE_RANDOM_YAW = 0x800, /* faces a random way */
#ifdef VERSION_F2
    EFFECT_TABLE_RANDOM_SIZE = 0x1000, /* is made 0.5 to 1 times its size, by chance */
    EFFECT_TABLE_FOLLOW_OFFSET = 0x2000 /* follows its target's place; only its offset takes the target's turn */
#else
    EFFECT_TABLE_FACE_CAMERA = 0x1000 /* stays in front of the camera */
#endif
};

/* What an effect does when its time is up (Obj250L.endMode). */
enum EffectEndMode {
    EFFECT_END_LOOP = 0,            /* starts again */
    EFFECT_END_FREE = 1,            /* frees itself */
    EFFECT_END_HOLD = 2             /* stays on its last frame */
};

/* How an effect is drawn (Obj250L.flags; Effect_QueueList0 and Effect_QueueList1 read them). */
enum EffectDrawFlag {
    EFFECT_BY_PARTS = 0x2000,       /* its parts are drawn, and freed at its end, one by one */
    EFFECT_IN_WORLD = 0x8000,       /* drawn in the 3D world, not as a flat picture */
    EFFECT_SORT_BY_DEPTH = 0x10000  /* (list 1) sorted by its depth, not by its distance from the camera */
};

/* A part's flags. */
enum EffectPartFlag {
    EFFECT_PART_TINTED = 0x40,      /* keeps the colour Effect_SetTint gave it */
    EFFECT_PART_FACES_CAMERA = 0x800 /* turned to face the camera, not the way its effect is (Effect_BuildPartMatrix) */
};

#endif

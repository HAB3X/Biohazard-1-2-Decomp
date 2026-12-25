// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | game > player > reload_steps.c */
/* The steps in which a character loads its gun: from the reload button or the item screen's "load" (action 1, steps
   0x38, 0x3E and 0x3F, Char_StepReload), or by combining two items on the item screen (step 0x40,
   Char_StepCombineItems). The player sees the character put in a whole magazine, or push in rounds one at a time.
   Both games list these functions at the same steps of their step tables.
   Each gun has a loading style, a mark in the flags of its gWeapons row (the table of weapon properties): 0x20 the
   guns loaded with a magazine (handguns, the submachine gun, the assault rifle, the nail gun, the shooters); 0x40 the
   revolvers; 0x80 the grenade launchers (and in File 1 also the Shotgun E and the Hunting Rifle); 0x100 the shotguns
   (File 2 also the Shotgun E and the Hunting Rifle); 0x200, set beside 0x20, the submachine gun alone. Each style
   has its own parts and animations. Animations: the motion numbers (0x2062 to 0x2072) are the hands' loading
   animations, named here by where the code plays them. Blends ("over 10") are in animation frames.
   Frames: 30 a second.

   Games: Both games.
   Versions: Japanese. */

#include "grabbed.h"
#include "reload_steps.h"
#include "ctrl_bits.h"
#include "enums/actor_type.h"
#include "enums/condition.h"

/* Goes on to the next part and starts a loading animation for the hands (`motion`, blended in over `blend`
   animation frames). First it starts the plain standing animation 0x200D as if the character were in Fine health, so
   the legs stand normally while the arms load whatever its health; then it puts the real health back. */
#define PLAY_WITH_HANDS(motion, blend)                                              \
    o->act[2]++;                                                                    \
    o->condition = CONDITION_FINE;                                                  \
    Char_StartMotion(o, 0x200D, 0.0f, 10.0f);                                       \
    o->condition = condition;                                                       \
    Char_StartMotion(o, motion, 0.0f, blend)

/* Moves the animation on by one frame; when the hands' animation (track 1) reaches its end (event bit 0x40), goes
   on to `part`. */
#define WAIT_THEN(part)                                                             \
    Actor_AdvanceMotionTracks(o, o->motionSpeed);                                   \
    if (o->motionTracks[1].event & 0x40) {                                          \
        o->act[2] = part;                                                           \
    }

/* The item screen's round-by-round loading: each time the hands' animation comes round (event bit 0x40) one round
   moves from loadWith into loadItem (Char_UseItem, up to 1). It goes on to `part` when the rounds run out (answer 3),
   the gun is full, or this machine's player stopped it: by pressing the run button (CTRL_RUN), or when `stop` is 1
   (the caller passes the item screen's byte D_00389744, which the item screen lowers when a confirm box closes; what
   it counts is not known yet). act[3] 0xFF marks "stop at the next round". */
#define USE_ONE_AFTER_ANOTHER(part, stop)                                           \
    if (o->kind == gGamePlayerNo[0]) {                                              \
        if (o->ctrl.pressed & CTRL_RUN) {                                           \
            o->act[3] = 0xFF;                                                       \
        }                                                                           \
        if (stop == 1) {                                                            \
            o->act[3] = 0xFF;                                                       \
        }                                                                           \
    }                                                                               \
    Actor_AdvanceMotionTracks(o, o->motionSpeed);                                   \
    if (o->motionTracks[1].event & 0x40) {                                          \
        switch (Char_UseItem(o, 0, o->loadItem, o->loadWith, 1)) {                  \
        case 3:                                                                     \
            o->act[2] = part;                                                       \
            break;                                                                  \
        }                                                                           \
        if (o->act[3] == 0xFF) {                                                    \
            o->act[2] = part;                                                       \
        }                                                                           \
        if (slot->count == ItemSlot_GetInfo(slot->index)->max) {                    \
            o->act[2] = part;                                                       \
        }                                                                           \
    }

/* The same round-by-round loading for Char_StepReload: one round each time round, from the item found at loadPlace
   into the gun in hand, until the rounds run out, the gun is full, or this machine's player presses the run button
   (CTRL_RUN). */
#define LOAD_ONE_AFTER_ANOTHER(part)                                                \
    if (o->kind == gGamePlayerNo[0] && (o->ctrl.pressed & CTRL_RUN)) {              \
        o->act[3] = 0xFF;                                                           \
    }                                                                               \
    Actor_AdvanceMotionTracks(o, o->motionSpeed);                                   \
    if (o->motionTracks[1].event & 0x40) {                                          \
        switch (Char_UseItem(o, 0, slot->index, o->items[o->loadPlace], 1)) {       \
        case 3:                                                                     \
            o->act[2] = part;                                                       \
            break;                                                                  \
        }                                                                           \
        if (o->act[3] == 0xFF) {                                                    \
            o->act[2] = part;                                                       \
        }                                                                           \
        if (slot->count == ItemSlot_GetInfo(slot->index)->max) {                    \
            o->act[2] = part;                                                       \
        }                                                                           \
    }

/* Action 1, step 0x40: loading one item with another after the player combines them on the item screen. Runs once a
   frame while the step lasts; the player sees the character load the gun (or fill a magazine) and then stand again.
   In: o, the character; loadItem is the item that gets filled, loadWith what fills it, and act[3] on the first frame
   is the way to load (Item_FindPairAction's answer, kept in loadWay): 1 a magazine into a gun of style 0x20; 3 a
   magazine into a gun of style 0x40; 5 to 9 loose rounds into a gun of style 0x20, 0x40, 0x80, 0x100 or 0x200; 10 and
   11 loose rounds into a magazine. Ways 2 and 4 never come (their parts would be 0x64 and 0x6E).
   Parts (act[2]):
     0           start; for ways 1, 3 and 5 to 9 a gun not in hand is taken in hand first (step 0x2F, which comes
                 back to part 1 of this step)
     1           pick the way's parts: ten times the way (way 9 uses way 5's parts)
     0xA-0xF     way 1: the magazine goes in at once, then two more animations (the last one left out for style 0x200)
     0x1E-0x25   way 3: the magazine goes in at once, then three more animations
     0x32-0x37   ways 5 and 9: round by round (USE_ONE_AFTER_ANOTHER), then a last animation (not for way 9)
     0x3C-0x43   way 6: round by round, then a last animation
     0x46-0x47   way 7: round by round
     0x50-0x53   way 8: round by round, then a last animation; File 2 has its own animations for the Shotgun E
                 and the Hunting Rifle
     0x64, 0x6E  ways 10 and 11: all the rounds go into the magazine at once, with no animation
     0xFF        done: the upper body's idle animation 0x2051, back to standing (action 1, step 0)
   The macros PLAY_WITH_HANDS (start a hands' loading animation), WAIT_THEN (wait for it to end) and
   USE_ONE_AFTER_ANOTHER (load round by round) are explained at the top of this file.
   How the games differ: in File 1, way 6's parts 0x3D and 0x3F go on to 0x34 and 0x36 (way 5's), so way 6 plays like
   way 5 after its first animation; File 2 stays in way 6's own parts. File 2 alone gives the Shotgun E and Hunting
   Rifle their own animations (ways 8) and notes which one played in loadShown (2, 1).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Char_StepCombineItems(DrawObjFull *o) {
    u8 condition = o->condition;
    ItemSlot *slot = &gRoomItems[o->loadItem];

    o->flags |= 0x100; /* mark 0x100 in its flags for this frame (what it changes is not known yet) */
    if (Char_TakeMotionChange(o)) {
        stand_again(o, 10.0f);
        return;
    }
    switch (o->act[2]) {
    /* 0: start the step; a gun to be loaded that is not in hand is taken in hand first (step 0x2F) */
    case 0:
        o->motionKind = 0x1C; /* what others see it doing: number 0x1C (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        o->act[2]++; /* on to the next piece */
        o->loadWay = o->act[3];
        switch (o->loadWay) {
        case 0:
        case 2:
        case 4:
            break;
        /* 1: go to the way's parts (ten times the way); 0x100000 in flags marks a hand item that holds nothing (what
           reads it is not known yet) */
        case 1:
        case 3:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
            if (o->handItem != o->loadItem) {
                o->itemEvents |= 0x40;
                o->useItem = o->loadItem;
                start_step(o, 1, 0x2F);
                o->act[3] = 0x40;
            }
            break;
        }
        break;
    case 1:
        o->act[2] = o->loadWay * 10;
        if (gRoomItemCount[o->handItem][0] == 0) {
            o->flags |= 0x100000;
        }
        switch (o->act[2]) {
        case 20:
            o->act[2] = 0x64;
            break;
        case 40:
            o->act[2] = 0x6E;
            break;
        case 90:
            o->act[2] = 0x32;
            break;
        }
        break;
    /* done: the upper body's idle animation, back to standing */
    case 0xFF:
        Char_StartMotion(o, 0x2051, 0.0f, 10.0f);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        break;
    /* way 1, a magazine into a style-0x20 gun: the first animation, and the magazine goes in at once */
    case 0xA:
        PLAY_WITH_HANDS(0x2064, 6.0f);
        o->motionTracks[0].restart = 1;
        Char_UseItem(o, 0, o->loadItem, o->loadWith, 1);
        break;
    case 0xB:
        WAIT_THEN(0xC);
        break;
    /* the second animation */
    case 0xC:
        PLAY_WITH_HANDS(0x2066, 10.0f);
        o->motionTracks[0].restart = 1;
        break;
    case 0xD:
        WAIT_THEN(0xE);
        break;
    /* the last animation (style 0x200 guns stand again without it) */
    case 0xE:
        if (gWeapons[(u16)o->weaponKind][0] & 0x200) {
            stand_again(o, 10.0f);
            break;
        }
        PLAY_WITH_HANDS(0x2067, 10.0f);
        o->motionTracks[0].restart = 1;
        break;
    case 0xF:
        WAIT_THEN(0xFF);
        break;
    /* way 3, a magazine into a style-0x40 gun: the first animation, and the magazine goes in at once */
    case 0x1E:
        PLAY_WITH_HANDS(0x2064, 10.0f);
        o->motionTracks[0].restart = 1;
        Char_UseItem(o, 0, o->loadItem, o->loadWith, 1);
        break;
    case 0x1F:
        WAIT_THEN(0x20);
        break;
    /* then three more animations, each played to its end */
    case 0x20:
        PLAY_WITH_HANDS(0x2062, 10.0f);
        o->motionTracks[0].restart = 1;
        break;
    case 0x21:
        WAIT_THEN(0x22);
        break;
    case 0x22:
        PLAY_WITH_HANDS(0x2066, 10.0f);
        o->motionTracks[0].restart = 1;
        break;
    case 0x23:
        WAIT_THEN(0x24);
        break;
    case 0x24:
        PLAY_WITH_HANDS(0x2063, 10.0f);
        o->motionTracks[0].restart = 1;
        break;
    case 0x25:
        WAIT_THEN(0xFF);
        break;
    /* ways 5 and 9, loose rounds into a style-0x20 or 0x200 gun: the first animation */
    case 0x32:
        PLAY_WITH_HANDS(0x2064, 10.0f);
        o->motionTracks[0].restart = 1;
        break;
    case 0x33:
        WAIT_THEN(0x34);
        break;
    /* the repeating animation: one round each time it comes round */
    case 0x34:
        PLAY_WITH_HANDS(0x2065, 10.0f);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 0x35:
        /* round by round; D_00389744 is the item screen's stop byte (see USE_ONE_AFTER_ANOTHER at the top) */
        USE_ONE_AFTER_ANOTHER(0x36, D_00389744[0]);
        break;
    /* the last animation (way 9 stands again without it) */
    case 0x36:
        if (o->loadWay == 9) {
            stand_again(o, 10.0f);
            break;
        }
        PLAY_WITH_HANDS(0x2067, 10.0f);
        o->motionTracks[0].restart = 1;
        break;
    case 0x37:
        WAIT_THEN(0xFF);
        break;
    /* way 6, loose rounds into a style-0x40 gun: the first animation; File 1 then goes on in way 5's parts */
    case 0x3C:
        PLAY_WITH_HANDS(0x2064, 10.0f);
        o->motionTracks[0].restart = 1;
        break;
    case 0x3D:
        WAIT_THEN(VER(0x34, 0x3E));
        break;
    /* (File 2 only) the second animation */
    case 0x3E:
        PLAY_WITH_HANDS(0x2062, 10.0f);
        o->motionTracks[0].restart = 1;
        break;
    case 0x3F:
        WAIT_THEN(VER(0x36, 0x40));
        break;
    /* the repeating animation: one round each time it comes round */
    case 0x40:
        PLAY_WITH_HANDS(0x2065, 10.0f);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 0x41:
        USE_ONE_AFTER_ANOTHER(0x42, D_00389744[0]);
        break;
    /* the last animation */
    case 0x42:
        PLAY_WITH_HANDS(0x2063, 10.0f);
        o->motionTracks[0].restart = 1;
        break;
    case 0x43:
        WAIT_THEN(0xFF);
        break;
    /* way 7, loose rounds into a style-0x80 gun: the repeating animation, then done */
    case 0x46:
        PLAY_WITH_HANDS(0x206C, 10.0f);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 0x47:
        USE_ONE_AFTER_ANOTHER(0xFF, D_00389744[0]);
        break;
    /* way 8, loose rounds into a style-0x100 gun: the repeating animation (File 2: its own for the Shotgun E
       and the Hunting Rifle) */
    case 0x50:
#ifdef VERSION_F2
        switch (gRoomItemId[o->handItem][0]) {
        case 12:
            PLAY_WITH_HANDS(0x2071, 10.0f);
            Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
            break;
        case 13:
            PLAY_WITH_HANDS(0x206F, 10.0f);
            Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
            break;
        default:
            PLAY_WITH_HANDS(0x206D, 10.0f);
            Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
            break;
        }
        break;
#else
        PLAY_WITH_HANDS(0x206D, 10.0f);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
#endif
    case 0x51:
        USE_ONE_AFTER_ANOTHER(0x52, D_00389744[0]);
        break;
    /* the last animation (File 2: its own for the Shotgun E and the Hunting Rifle) */
    case 0x52:
#ifdef VERSION_F2
        switch (gRoomItemId[o->handItem][0]) {
        case 12:
            PLAY_WITH_HANDS(0x2072, 10.0f);
            o->motionTracks[0].restart = 1;
            o->loadShown = 2;
            break;
        case 13:
            PLAY_WITH_HANDS(0x2070, 10.0f);
            o->motionTracks[0].restart = 1;
            o->loadShown = 1;
            break;
        default:
            PLAY_WITH_HANDS(0x206E, 10.0f);
            o->motionTracks[0].restart = 1;
            break;
        }
        break;
#else
        PLAY_WITH_HANDS(0x206E, 10.0f);
        o->motionTracks[0].restart = 1;
        break;
#endif
    case 0x53:
        WAIT_THEN(0xFF);
        break;
    /* ways 10 and 11 (and 2 and 4, which never come): every round that fits goes into the magazine at once (up to
       0xFF), and the character stands again */
    case 0x64:
        Char_UseItem(o, 0, o->loadItem, o->loadWith, 0xFF);
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
        break;
    case 0x6E:
        Char_UseItem(o, 0, o->loadItem, o->loadWith, 0xFF);
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
        break;
    }
}

/* Action 1, steps 0x38, 0x3E and 0x3F: loading the gun in hand from what the character carries. Runs once a frame
   while the step lasts. The player sees the character put in a whole magazine if it carries one that holds more than
   the gun (Char_FindItemPlaceForUse kind 0xC), else push in loose rounds one at a time (kind 1), with the animations
   of the gun's loading style. Step 0x3E is the item screen's "load" (Char_DrawItemForUse). Step 0x3F lowers the gun
   first. In step 0x38 the round-by-round loading goes on only while this machine's player holds the use-item button
   (the use-item check, its raw label advance_item_use_phase_a, and the two like it); in 0x3E and 0x3F until the run
   button is pressed.
   Parts (act[2]):
     0, 1        start; step 0x3F goes to part 5 first; then pick the parts by loading style: 0x20 and 0x200 go to
                 0xA, 0x40 to 0x32, 0x80 to 0x5A, 0x100 to 0x78
     5, 6        step 0x3F: the gun's lowering animation (the first of its hold style's animations in D_006F17B8, a
                 list of 16 animation numbers for each way of holding a weapon); hold styles 2 and 7
                 then play the standing animation 0x2050; then part 1
     7           put item useItem in hand at animation frame 26 (34 in Danger health), then part 1; this function
                 never sets part 7 itself
     0xA, 0xC    styles 0x20 and 0x200: look for a magazine (to 0x14), else loose rounds (to 0x28), else done
     0x14-0x19   the magazine goes in at once, then two more animations (style 0x200 skips the last)
     0x28-0x2D   round by round, then a last animation (style 0x200 skips it)
     0x32, 0x34  style 0x40: a magazine (to 0x3C), else loose rounds (to 0x50)
     0x3C-0x43   the magazine goes in at once, then three more animations
     0x50-0x57   two animations, round by round, then a last animation
     0x5A        style 0x80: loose rounds only (to 0x6E)
     0x6E, 0x6F  round by round
     0x78        style 0x100: loose rounds only (to 0x8C)
     0x8C-0x8F   round by round, then a last animation; File 2 has its own animations for the Shotgun E and the
                 Hunting Rifle
     0xFF        done (also when the gun is full or nothing fits): the upper body's idle animation 0x2051, back to
                 standing (action 1, step 0)
   @bug: with nothing to load, parts 0x34, 0x5A and 0x78 set "done" (0xFF) but run on into the next part. Its first
   line adds 1 to the part number, and the part number is kept in one byte (0 to 255), so 0xFF (255) + 1 comes back
   round to 0 and the step starts over instead of ending (0x34's next part also uses item place 0xFF, past the end of
   the carried items).
   The macros PLAY_WITH_HANDS, WAIT_THEN and LOAD_ONE_AFTER_ANOTHER are explained at the top of this file.
   How the games differ: File 2 alone gives the Shotgun E and Hunting Rifle their own animations and notes which one
   played in loadShown (2, 1).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Char_StepReload(DrawObjFull *o) {
    u8 condition = o->condition;
    ItemSlot *slot = &gRoomItems[o->handItem];

    o->flags |= 0x100; /* mark 0x100 in its flags for this frame (what it changes is not known yet) */
    if (Char_TakeMotionChange(o)) {
        stand_again(o, 10.0f);
        return;
    }
    switch (o->act[2]) {
    /* 0: start the step; step 0x3F lowers the gun first (part 5); the others run on into part 1 */
    case 0:
        o->motionKind = 0x1C; /* what others see it doing: number 0x1C (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        o->act[2]++; /* on to the next piece */
        if (gRoomItemCount[o->handItem][0] == 0) {
            o->flags |= 0x100000;
        }
        if (o->act[1] == 0x3F) {
            o->act[2] = 5;
            /* the lowering animation: D_006E5945 is byte 1 of each 0x44-byte (68-byte) gWeapons row, the gun's hold
               style; D_006F17B8 gives that style's animations */
            Char_StartMotion(o, D_006F17B8[D_006E5945[(u16)o->weaponKind * 0x44]][0], 0.0f, 10.0f);
            break;
        }
    /* 1: pick the parts by the gun's loading style */
    case 1:
        switch (gWeapons[(u16)o->weaponKind][0] & 0x1E0) {
        case 0x20:
            o->act[2] = 0xA;
            break;
        case 0x40:
            o->act[2] = 0x32;
            break;
        case 0x80:
            o->act[2] = 0x5A;
            break;
        case 0x100:
            o->act[2] = 0x78;
            break;
        case 0x200:
            o->act[2] = 0xA;
            break;
        }
        break;
    /* styles 0x20 and 0x200: done when full; to 0x14 with a magazine; else run on into 0xC */
    case 0xA:
        o->loadPlace = Char_FindItemPlaceForUse(o, o->handItem, 0xC);
        if (slot->count == ItemSlot_GetInfo(slot->index)->max) {
            o->act[2] = 0xFF;
            break;
        }
        if (o->loadPlace != 0xFF) {
            o->act[2] = 0x14;
            break;
        }
        o->act[2] = 0xC;
    /* to 0x28 with loose rounds; else done (runs on into 0xFF) */
    case 0xC:
        o->loadPlace = Char_FindItemPlaceForUse(o, o->handItem, 1);
        if (slot->count == ItemSlot_GetInfo(slot->index)->max) {
            o->act[2] = 0xFF;
            break;
        }
        if (o->loadPlace != 0xFF) {
            o->act[2] = 0x28;
            break;
        }
        o->act[2] = 0xFF;
    /* done: the upper body's idle animation, back to standing */
    case 0xFF:
        Char_StartMotion(o, 0x2051, 0.0f, 10.0f);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        break;
    /* a magazine: the first animation, and the magazine goes in at once */
    case 0x14:
        PLAY_WITH_HANDS(0x2064, 10.0f);
        o->motionTracks[0].restart = 1;
        Char_UseItem(o, 0, slot->index, o->items[o->loadPlace], 1);
        break;
    case 0x15:
        WAIT_THEN(0x16);
        break;
    /* the second animation; style 0x200 then ends */
    case 0x16:
        PLAY_WITH_HANDS(0x2066, 10.0f);
        o->motionTracks[0].restart = 1;
        break;
    case 0x17:
        if (gWeapons[(u16)o->weaponKind][0] & 0x200) {
            WAIT_THEN(0xFF);
        } else {
            WAIT_THEN(0x18);
        }
        break;
    /* the last animation */
    case 0x18:
        PLAY_WITH_HANDS(0x2067, 10.0f);
        o->motionTracks[0].restart = 1;
        break;
    case 0x19:
        WAIT_THEN(0xFF);
        break;
    /* loose rounds: the first animation */
    case 0x28:
        PLAY_WITH_HANDS(0x2064, 10.0f);
        o->motionTracks[0].restart = 1;
        break;
    case 0x29:
        WAIT_THEN(0x2A);
        break;
    /* the repeating animation: one round each time it comes round (step 0x38: while the use-item button is held) */
    case 0x2A:
        PLAY_WITH_HANDS(0x2065, 10.0f);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 0x2B:
        switch (o->act[1]) {
        case 0x3E:
        case 0x3F:
            if (gWeapons[(u16)o->weaponKind][0] & 0x200) {
                LOAD_ONE_AFTER_ANOTHER(0xFF);
            } else {
                LOAD_ONE_AFTER_ANOTHER(0x2C);
            }
            break;
        case 0x38:
            if (gWeapons[(u16)o->weaponKind][0] & 0x200) {
                advance_item_use_phase_a(o, slot, 0xFF);
            } else {
                advance_item_use_phase_a(o, slot, 0x2C);
            }
            break;
        }
        break;
    /* the last animation */
    case 0x2C:
        PLAY_WITH_HANDS(0x2067, 10.0f);
        o->motionTracks[0].restart = 1;
        break;
    case 0x2D:
        WAIT_THEN(0xFF);
        break;
    /* style 0x40: done when full; to 0x3C with a magazine; else run on into 0x34 */
    case 0x32:
        o->loadPlace = Char_FindItemPlaceForUse(o, o->handItem, 0xC);
        if (slot->count == ItemSlot_GetInfo(slot->index)->max) {
            o->act[2] = 0xFF;
            break;
        }
        if (o->loadPlace != 0xFF) {
            o->act[2] = 0x3C;
            break;
        }
        o->act[2] = 0x34;
    /* to 0x50 with loose rounds; else "done", but this runs on into 0x3C (the @bug above) */
    case 0x34:
        o->loadPlace = Char_FindItemPlaceForUse(o, o->handItem, 1);
        if (slot->count == ItemSlot_GetInfo(slot->index)->max) {
            o->act[2] = 0xFF;
            break;
        }
        if (o->loadPlace != 0xFF) {
            o->act[2] = 0x50;
            break;
        }
        o->act[2] = 0xFF;
    /* a magazine: the first animation, and the magazine goes in at once */
    case 0x3C:
        PLAY_WITH_HANDS(0x2064, 10.0f);
        o->motionTracks[0].restart = 1;
        Char_UseItem(o, 0, slot->index, o->items[o->loadPlace], 1);
        break;
    case 0x3D:
        WAIT_THEN(0x3E);
        break;
    /* then three more animations, each played to its end */
    case 0x3E:
        PLAY_WITH_HANDS(0x2062, 10.0f);
        o->motionTracks[0].restart = 1;
        break;
    case 0x3F:
        WAIT_THEN(0x40);
        break;
    case 0x40:
        PLAY_WITH_HANDS(0x2066, 10.0f);
        o->motionTracks[0].restart = 1;
        break;
    case 0x41:
        WAIT_THEN(0x42);
        break;
    case 0x42:
        PLAY_WITH_HANDS(0x2063, 10.0f);
        o->motionTracks[0].restart = 1;
        break;
    case 0x43:
        WAIT_THEN(0xFF);
        break;
    /* loose rounds: two animations */
    case 0x50:
        PLAY_WITH_HANDS(0x2064, 10.0f);
        o->motionTracks[0].restart = 1;
        break;
    case 0x51:
        WAIT_THEN(0x52);
        break;
    case 0x52:
        PLAY_WITH_HANDS(0x2062, 10.0f);
        o->motionTracks[0].restart = 1;
        break;
    case 0x53:
        WAIT_THEN(0x54);
        break;
    /* the repeating animation: one round each time it comes round (step 0x38: while the use-item button is held) */
    case 0x54:
        PLAY_WITH_HANDS(0x2065, 10.0f);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 0x55:
        switch (o->act[1]) {
        case 0x3E:
        case 0x3F:
            LOAD_ONE_AFTER_ANOTHER(0x56);
            break;
        case 0x38:
            advance_item_use_motion_b(o, slot, 0x56);
            break;
        }
        break;
    /* the last animation */
    case 0x56:
        PLAY_WITH_HANDS(0x2063, 10.0f);
        o->motionTracks[0].restart = 1;
        break;
    case 0x57:
        WAIT_THEN(0xFF);
        break;
    /* style 0x80: done when full; to 0x6E with loose rounds; else "done", but runs on into 0x6E (the @bug above) */
    case 0x5A:
        o->loadPlace = Char_FindItemPlaceForUse(o, o->handItem, 1);
        if (slot->count == ItemSlot_GetInfo(slot->index)->max) {
            o->act[2] = 0xFF;
            break;
        }
        if (o->loadPlace != 0xFF) {
            o->act[2] = 0x6E;
            break;
        }
        o->act[2] = 0xFF;
    /* the repeating animation: one round each time it comes round, then done */
    case 0x6E:
        PLAY_WITH_HANDS(0x206C, 10.0f);
        o->motionTracks[0].restart = 1;
        break;
    case 0x6F:
        LOAD_ONE_AFTER_ANOTHER(0xFF);
        break;
    /* style 0x100: done when full; to 0x8C with loose rounds; else "done", but this runs on into 0x8C (the @bug
       above) */
    case 0x78:
        o->loadPlace = Char_FindItemPlaceForUse(o, o->handItem, 1);
        if (slot->count == ItemSlot_GetInfo(slot->index)->max) {
            o->act[2] = 0xFF;
            break;
        }
        if (o->loadPlace != 0xFF) {
            o->act[2] = 0x8C;
            break;
        }
        o->act[2] = 0xFF;
    /* the repeating animation (File 2: its own for the Shotgun E and the Hunting Rifle) */
    case 0x8C:
#ifdef VERSION_F2
        switch (gRoomItemId[o->handItem][0]) {
        case 12:
            PLAY_WITH_HANDS(0x2071, 10.0f);
            Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
            break;
        case 13:
            PLAY_WITH_HANDS(0x206F, 10.0f);
            Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
            break;
        default:
            PLAY_WITH_HANDS(0x206D, 10.0f);
            Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
            break;
        }
        break;
#else
        PLAY_WITH_HANDS(0x206D, 10.0f);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
#endif
    /* one round each time it comes round (step 0x38: while the use-item button is held) */
    case 0x8D:
        switch (o->act[1]) {
        case 0x3E:
        case 0x3F:
            LOAD_ONE_AFTER_ANOTHER(0x8E);
            break;
        case 0x38:
            advance_item_use_motion_c(o, slot, 0x8E);
            break;
        }
        break;
    /* the last animation (File 2: its own for the Shotgun E and the Hunting Rifle) */
    case 0x8E:
#ifdef VERSION_F2
        switch (gRoomItemId[o->handItem][0]) {
        case 12:
            PLAY_WITH_HANDS(0x2072, 10.0f);
            o->motionTracks[0].restart = 1;
            o->loadShown = 2;
            break;
        case 13:
            PLAY_WITH_HANDS(0x2070, 10.0f);
            o->motionTracks[0].restart = 1;
            o->loadShown = 1;
            break;
        default:
            PLAY_WITH_HANDS(0x206E, 10.0f);
            o->motionTracks[0].restart = 1;
            break;
        }
        break;
#else
        PLAY_WITH_HANDS(0x206E, 10.0f);
        o->motionTracks[0].restart = 1;
        break;
#endif
    case 0x8F:
        WAIT_THEN(0xFF);
        break;
    /* 5: (step 0x3F) wait for the lowering animation to end; hold styles 2 and 7 then play the standing animation */
    case 5:
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) > 0) {
            if (D_006E5945[(u16)o->weaponKind * 0x44] == 2 || D_006E5945[(u16)o->weaponKind * 0x44] == 7) {
                o->act[2] = 6;
                Char_StartMotion(o, 0x2050, 0.0f, 10.0f); /* the standing animation, blended in over 10 frames */
            } else {
                o->act[2] = 1;
            }
        }
        break;
    /* 6: wait for the standing animation to end, then pick the parts */
    case 6:
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) > 0) {
            o->act[2] = 1;
        }
        break;
    /* 7: put item useItem in hand at animation frame 26 (34 in Danger health), then pick the parts when the
       animation ends */
    case 7:
        if (Motion_PassesFrame(o, 1, o->condition == CONDITION_DANGER ? 34.0f : 26.0f, 1.0f)) {
            o->handItem = o->useItem;
            gRoomItems[o->handItem].owner = o->type == ACTOR_TYPE_PLAYER ? o->kind + 1 : o->npcModel + 5;
            ItemSlot_ShowInHand(o->handItem);
            o->weaponKind = Char_GetHeldWeaponKind(o);
        }
        Actor_AdvanceMotionTracks(o, o->motionSpeed); /* move the animation on by one frame */
        if (!(o->motionTracks[1].frame < o->motionTracks[1].endFrame)) {
            o->act[2] = 1;
        }
        break;
    }
}

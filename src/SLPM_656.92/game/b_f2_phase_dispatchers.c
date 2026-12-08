/* GAME.BIN (File 2 only): the per-phase tail dispatchers of File 2's own code: each sets its control values, then jumps through its table to the function of the actor's current phase. */

#include "common.h"
#include "thing.h"

extern void (*jtbl_00726670[])(Thing *t);
extern void (*jtbl_007267A0[])(Thing *t);
extern void (*jtbl_00726850[])(Thing *t);
extern void (*jtbl_007268B0[])(Thing *t);
extern void (*jtbl_00726940[])(Thing *t);
extern void (*jtbl_00726A00[])(Thing *t);
extern void (*jtbl_00726BB0[])(Thing *t);
extern void (*jtbl_00726CE0[])(Thing *t);
extern void (*jtbl_0073C600[])(Thing *t);
extern void (*jtbl_0073C630[])(Thing *t);
extern void (*jtbl_0074C860[])(Thing *t);
extern void (*jtbl_0074E790[])(Thing *t);
extern void (*jtbl_0074ECD0[])(Thing *t);
extern void (*jtbl_0074EE20[])(Thing *t);
extern void (*jtbl_0074FF60[])(Thing *t);
extern void (*jtbl_0074FFB0[])(Thing *t);
extern void (*jtbl_00750140[])(Thing *t);
extern void (*jtbl_00750170[])(Thing *t);
extern void (*jtbl_00750F80[])(Thing *t);

void (*jtbl_00726670[])(Thing *t);
extern void (*jtbl_007267A0[])(Thing *t);
extern void (*jtbl_00726850[])(Thing *t);
extern void (*jtbl_007268B0[])(Thing *t);
extern void (*jtbl_00726940[])(Thing *t);
extern void (*jtbl_00726A00[])(Thing *t);
extern void (*jtbl_00726BB0[])(Thing *t);
extern void (*jtbl_00726CE0[])(Thing *t);
extern void (*jtbl_0073C600[])(Thing *t);
extern void (*jtbl_0073C630[])(Thing *t);
extern void (*jtbl_0074C860[])(Thing *t);
extern void (*jtbl_0074E790[])(Thing *t);
extern void (*jtbl_0074ECD0[])(Thing *t);
extern void (*jtbl_0074EE20[])(Thing *t);
extern void (*jtbl_0074FF60[])(Thing *t);
extern void (*jtbl_0074FFB0[])(Thing *t);
extern void (*jtbl_00750140[])(Thing *t);
extern void (*jtbl_00750170[])(Thing *t);
extern void (*jtbl_00750F80[])(Thing *t);

/* Runs the handler for the actor's current phase. */
void func_006757D0(Thing *t) {
    jtbl_00726850[t->act[2]](t);
}

/* Runs the handler for the actor's current phase. */
void func_00675CA0(Thing *t) {
    jtbl_007268B0[t->act[2]](t);
}

/* Runs the handler for the actor's current phase. */
void func_00676410(Thing *t) {
    jtbl_00726940[t->act[2]](t);
}

/* Runs the handler for the actor's current phase. */
void func_006776F0(Thing *t) {
    jtbl_00726A00[t->act[2]](t);
}

/* Runs the handler for the actor's current phase. */
void func_0067BCE0(Thing *t) {
    jtbl_00726BB0[t->act[2]](t);
}

/* Runs the handler for the actor's current substate. */
void func_0067D000(Thing *t) {
    jtbl_00726670[t->act[1]](t);
}

/* Sets the actor's control value to 8 and runs the handler for its current phase. */
void func_00683450(Thing *t) {
    FIELD(t, s16, 0x546) = 8;
    jtbl_00726CE0[t->act[2]](t);
}

/* Runs the handler for the actor's current substate. */
void func_00684510(Thing *t) {
    jtbl_007267A0[t->act[1]](t);
}

/* Runs the handler for the actor's current substate. */
void func_006994A0(Thing *t) {
    jtbl_0073C600[t->act[1]](t);
}

/* Runs the handler for the actor's current substate. */
void func_0069CA00(Thing *t) {
    jtbl_0073C630[t->act[1]](t);
}

/* Runs the handler for the actor's current substate. */
void func_006CF640(Thing *t) {
    jtbl_0074C860[t->act[1]](t);
}

/* Runs the handler for the actor's kind. */
void dispatch_actor_snapshot_pose_policy(Thing *t) {
    jtbl_0074E790[t->kind](t);
}

/* Runs the handler for the actor's current substate. */
void func_006F6830(Thing *t) {
    jtbl_0074ECD0[t->act[1]](t);
}

/* Runs the handler for the actor's type. */
void func_006FA230(Thing *t) {
    jtbl_0074EE20[t->type](t);
}

/* Runs the handler for the actor's current substate. */
void func_006FE890(Thing *t) {
    jtbl_0074FF60[t->act[1]](t);
}

/* Runs the handler for the actor's current substate. */
void func_00700190(Thing *t) {
    jtbl_0074FFB0[t->act[1]](t);
}

/* Runs the handler for the actor's current substate. */
void func_007046C0(Thing *t) {
    jtbl_00750140[t->act[1]](t);
}

/* Runs the handler for the actor's current substate. */
void func_00705060(Thing *t) {
    jtbl_00750170[t->act[1]](t);
}

/* Runs the handler for the actor's type. */
void func_00713EC0(Thing *t) {
    jtbl_00750F80[t->type](t);
}

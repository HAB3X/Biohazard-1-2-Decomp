#include "common.h"
#include "thing.h"

void func_005B79C0(Thing *t);
void func_005B7A30(Thing *t);
void func_005B7B10(Thing *t);
void func_005B7C80(Thing *t);
void func_005B7EA0(Thing *t);
void func_005B7F70(Thing *t);

void func_006F4DE0(Thing *t);
void func_006F4E50(Thing *t);
void func_006F4F30(Thing *t);
void func_006F50A0(Thing *t);
void func_006F52C0(Thing *t);
void func_006F5390(Thing *t);
void func_005B80E0(Thing *t);
void func_006F4D40(Thing *t);
void func_006F5500(Thing *t);

/* Runs the handler for the actor's current step (six steps). */
void func_005B7920(Thing *t) {
    switch (t->act[2]) {
    case 0:
        func_005B79C0(t);
        break;
    case 1:
        func_005B7A30(t);
        break;
    case 2:
        func_005B7B10(t);
        break;
    case 3:
        func_005B7C80(t);
        break;
    case 4:
        func_005B7EA0(t);
        break;
    case 5:
        func_005B7F70(t);
        break;
    }
}

/* Runs the handler for the actor's current step (six steps). */
void func_005B80E0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        func_005B79C0(t);
        break;
    case 1:
        func_005B7A30(t);
        break;
    case 2:
        func_005B7B10(t);
        break;
    case 3:
        func_005B7C80(t);
        break;
    case 4:
        func_005B7EA0(t);
        break;
    case 5:
        func_005B7F70(t);
        break;
    }
}

/* Runs the handler for the actor's current step (six steps). */
void func_006F4D40(Thing *t) {
    switch (t->act[2]) {
    case 0:
        func_006F4DE0(t);
        break;
    case 1:
        func_006F4E50(t);
        break;
    case 2:
        func_006F4F30(t);
        break;
    case 3:
        func_006F50A0(t);
        break;
    case 4:
        func_006F52C0(t);
        break;
    case 5:
        func_006F5390(t);
        break;
    }
}

/* Runs the handler for the actor's current step (six steps). */
void func_006F5500(Thing *t) {
    switch (t->act[2]) {
    case 0:
        func_006F4DE0(t);
        break;
    case 1:
        func_006F4E50(t);
        break;
    case 2:
        func_006F4F30(t);
        break;
    case 3:
        func_006F50A0(t);
        break;
    case 4:
        func_006F52C0(t);
        break;
    case 5:
        func_006F5390(t);
        break;
    }
}

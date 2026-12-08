#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "zone.h"

s32 initialize_record_route_work_phase_from_flags_candidate(void *a, void *b);
s32 func_006B2460(void *a, void *b);
s32 func_00545410(void *a, void *b, u8 x, u8 y);
s32 func_005454A0(void *a, void *b, u8 x, u8 y);
s32 func_0070AD40(void *a, void *b, u8 x, u8 y);
s32 func_0070ADD0(void *a, void *b, u8 x, u8 y);

/* Runs the record route setup for the given record kind and variant; returns its result. */
s32 func_00545410(void *a, void *b, u8 x, u8 y) {
    s32 r = 0;

    if (y == 0) {
        switch (x) {
        case 0:
            r = initialize_record_route_work_phase_from_flags_candidate(a, b);
            break;
        }
    }
    if (y == 1) {
        switch (x) {
        case 0:
            r = func_006B2460(a, b);
            break;
        }
    }
    return r;
}

/* Runs the record route setup for the given record kind and variant; returns its result. */
s32 func_005454A0(void *a, void *b, u8 x, u8 y) {
    s32 r = 0;

    if (y == 0) {
        switch (x) {
        case 0:
            r = initialize_record_route_work_phase_from_flags_candidate(a, b);
            break;
        }
    }
    if (y == 1) {
        switch (x) {
        case 0:
            r = func_006B2460(a, b);
            break;
        }
    }
    return r;
}

/* Runs the record route setup for the given record kind and variant; returns its result. */
s32 func_0070AD40(void *a, void *b, u8 x, u8 y) {
    s32 r = 0;

    if (y == 0) {
        switch (x) {
        case 0:
            r = initialize_record_route_work_phase_from_flags_candidate(a, b);
            break;
        }
    }
    if (y == 1) {
        switch (x) {
        case 0:
            r = func_006B2460(a, b);
            break;
        }
    }
    return r;
}

/* Runs the record route setup for the given record kind and variant; returns its result. */
s32 func_0070ADD0(void *a, void *b, u8 x, u8 y) {
    s32 r = 0;

    if (y == 0) {
        switch (x) {
        case 0:
            r = initialize_record_route_work_phase_from_flags_candidate(a, b);
            break;
        }
    }
    if (y == 1) {
        switch (x) {
        case 0:
            r = func_006B2460(a, b);
            break;
        }
    }
    return r;
}

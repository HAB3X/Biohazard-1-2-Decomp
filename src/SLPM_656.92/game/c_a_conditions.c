#include "common.h"
#include "ver.h"
#include "object.h"
#include "talkcond.h"

s32 condition_compare_indexed_actor_d18_halfword_candidate(TalkCond *c, DrawObjFull *p);
s32 condition_compare_indexed_actor_fb0_byte_candidate(TalkCond *c, DrawObjFull *p);

s32 condition_compare_indexed_actor_d18_halfword_candidate(TalkCond *c, DrawObjFull *p) {
    switch (c->not) {
    case 0: {
        u16 f = ((u16 *)((u8 *)p + 0xD1C))[c->arg];

        return f == c->val;
    }
    case 1: {
        u16 f = ((u16 *)((u8 *)p + 0xD1C))[c->arg];

        return f != c->val;
    }
    case 2:
        return ((u16 *)((u8 *)p + 0xD1C))[c->arg] < c->val;
    case 3:
        return ((u16 *)((u8 *)p + 0xD1C))[c->arg] > c->val;
    case 4:
        return ((u16 *)((u8 *)p + 0xD1C))[c->arg] <= c->val;
    case 5:
        return ((u16 *)((u8 *)p + 0xD1C))[c->arg] >= c->val;
    default:
        return 0;
    }
}

s32 condition_compare_indexed_actor_fb0_byte_candidate(TalkCond *c, DrawObjFull *p) {
    switch (c->not) {
    case 0: {
        u8 f = *(u8 *)(c->arg + (s32)p + 0xFCC);

        return f == c->val;
    }
    case 1: {
        u8 f = *(u8 *)(c->arg + (s32)p + 0xFCC);

        return f != c->val;
    }
    case 2:
        return *(u8 *)(c->arg + (s32)p + 0xFCC) < c->val;
    case 3:
        return *(u8 *)(c->arg + (s32)p + 0xFCC) > c->val;
    case 4:
        return *(u8 *)(c->arg + (s32)p + 0xFCC) <= c->val;
    case 5:
        return *(u8 *)(c->arg + (s32)p + 0xFCC) >= c->val;
    default:
        return 0;
    }
}

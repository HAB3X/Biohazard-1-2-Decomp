#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"

void EvFlag_PutAsOurs(s32 id, s32 on);
void Job_Clear(Thing *t);
void *create_callback_task(void *owner, void *fn);
void func_00715760(void);
s32 resolve_resource_byte_id_table32(u8 id);

/* Waits until the player flags match a mask, then sets an event flag and frees the job. */
void func_006FD380(Thing *t) {
    u32 *r = (u32 *)((u8 *)t + 0x60);

    switch (FIELD(t, s8, 4)) {
    case 0:
        (*(u8 *)0x491192) = 0;
        (*(s8 *)((s32)t + 4))++;
    case 1:
        if (r[0] == ((*(u8 *)0x491192) & (u8)r[0])) {
            EvFlag_PutAsOurs(r[1], 1);
            Job_Clear(t);
        }
        break;
    }
}

/* Starts a callback task for the job and then frees the job. */
void func_00714FC0(Thing *t) {
    u8 *task;
    u8 *r = (u8 *)t + 0x60;

    switch (FIELD(t, s8, 4)) {
    case 0:
        (*(s8 *)((s32)t + 4))++;
        if ((task = create_callback_task(t, func_00715760)) != NULL) {
            task[6] = resolve_resource_byte_id_table32(r[8]);
        }
        break;
    case 1:
        Job_Clear(t);
        break;
    }
}

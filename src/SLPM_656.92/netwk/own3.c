/* File 2's own functions (no File 1 twin), first drafted with m2c, matching. Names and types are placeholders until
   someone works out what they do. */
#include "common.h"
#include "netwk_f2.h"

extern s32 D_0062B670[];
extern s8 D_0062DCBC[];
extern s8 D_0062DCC0[];
extern s8 D_0062E231[];
extern s8 D_0062E230[];
extern s8 D_0062E23E[];
extern s8 D_0062E23F[];
extern s8 D_0062E240[];
extern s8 D_0062E241[];
extern s32 D_0062E682[];
extern s32 D_0062E684[];
s32 cnLBS_Get_MatchEntryJoinUser(u16, s32 *, s32 *);
s32 cnetGet_Room_LastRecvNumber(u16 *);
s32 func_00542840(s8 *);
void *allocate_first_free_overlay_callback_slot();
s32 build_character_choice_descriptors_from_eight_base_ids_and_unlock_bits(s32);
extern s32 func_005CDE80[];
s32 func_005D0BE0();
s32 func_005D0CF0(void *);
s32 memset(s32 *, s32, s32);

void func_005A57D0(void);
void lobby_state_reset_enter(s32 arg0);
void room_action_validate_step(void *arg0, void *arg1);
void room_sel_apply_2u16_to_screen(void);
void ui_alloc_render_record(s32 arg0, s8 arg1);

void func_005A57D0(void) {
    D_0062E231[0] = 0;
    D_0062E23E[0] = 0;
    D_0062E230[0] = 2;
    D_0062E23F[0] = 0;
    D_0062E240[0] = 0;
    D_0062E241[0] = 0;
    func_00542840(D_0062E230);
    D_0062DCBC[0] = 0;
    D_0062DCC0[0] = 0;
    memset(D_0062B670, 0, 0x1464);
    memset((s32 *)&D_0062EB00, 0, 0x20);
}

void lobby_state_reset_enter(s32 arg0) {
    D_0062E231[0] = 0;
    D_0062E23E[0] = 0;
    D_0062E23F[0] = 0;
    D_0062E230[0] = 0xE;
    D_0062E240[0] = 0;
    D_0062E241[0] = 0;
    func_00542840(D_0062E230);
    D_0062DCBC[0] = 0;
    D_0062DCC0[0] = 0;
    build_character_choice_descriptors_from_eight_base_ids_and_unlock_bits(arg0);
}

void room_action_validate_step(void *arg0, void *arg1) {
    s32 temp_v0;

    *(s16 *)((u8 *)arg1 + 4) = (s16) (*(s16 *)((u8 *)arg1 + 4) - 1);
    if (*(s16 *)((u8 *)arg1 + 4) <= 0) {
        *(u8 *)((u8 *)arg1 + 1) = (u8) (*(u8 *)((u8 *)arg1 + 1) + 1);
        temp_v0 = func_005D0BE0();
        if (temp_v0 == 0) {
            func_005D0CF0(arg0);
            return;
        }
        *(s8 *)((u8 *)arg0 + 0x1044) = (s8) (temp_v0 + 2);
    }
}

void room_sel_apply_2u16_to_screen(void) {
    u16 sp1E;

    if ((D_0062E230[0] == 4) || (D_0062E230[0] == 0xE)) {
        cnetGet_Room_LastRecvNumber(&sp1E);
        cnLBS_Get_MatchEntryJoinUser(sp1E, D_0062E682, D_0062E684);
    }
}

void ui_alloc_render_record(s32 arg0, s8 arg1) {
    void *temp_v0;

    temp_v0 = allocate_first_free_overlay_callback_slot();
    if (temp_v0 != NULL) {
        *(s8 *)((u8 *)temp_v0 + 0) = 1;
        *(s8 *)((u8 *)temp_v0 + 1) = 0;
        *(s8 *)((u8 *)temp_v0 + 3) = arg1;
        *(s32 **)((u8 *)temp_v0 + 0xC) = func_005CDE80;
        *(s32 *)((u8 *)temp_v0 + 0x10) = arg0;
    }
}

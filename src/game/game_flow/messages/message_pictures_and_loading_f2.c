// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > game flow > messages > message_pictures_and_loading_f2.c */
/* File 2's pictures for the characters of a message, and the text on the loading screen. */

#include "common.h"
#include "enums/actor_type.h"
#include "message_pictures_and_loading_f2.h"

/* Loads the pictures a character needs for a message: its own ones once for a scene, and those of the scenario each
   time.
   File 2 only. */
void Msg_LoadCharacterPictures(ActorF2 *o, u16 a, u16 b, u16 key) {
    s32 i;
    s32 n;
    u8 *end;
    u8 load = 0;

    if (D_0024B174 != 0) {
        for (i = 0; i < D_0024B174; i++) {
            if (D_0070F770[i].who != o) {
                load = 1;
            } else if (key != D_0070F770[i].key) {
                load = 1;
            }
        }
    } else {
        load = 1;
    }
    switch (o->type) {
    case ACTOR_TYPE_PLAYER:
        if (o->form != 1) {
            return;
        }
        n = o->set + 1;
        sprintf(D_0070F570, D_0070B910, o->set);
        break;
    case ACTOR_TYPE_NPC:
        if (o->form != 1) {
            return;
        }
        n = 0;
        sprintf(D_0070F570, D_0070B930, o->unkBC8);
        break;
    default:
        return;
    }
    if (load) {
        gfx_decode_image_dispatch(D_0070F570, (s32)D_313824[0] + D_0024B174 * 0xC00, 0x20001, 0);
        D_0070F770[D_0024B174].who = o;
        D_0070F770[D_0024B174].key = key;
        D_0024B174++;
    }
    if (D_0024B170 >= 0x20) {
        cScriptBase_sm_printf(D_0070B950);
    }
    sprintf(D_0070F570, D_0070B970, gOptionsScenario[0], a, b, n);
    end = (u8 *)gfx_decode_image_dispatch(D_0070F570, D_0070F670[D_0024B170].at, 0x20001, 0);
    D_0070F670[D_0024B170].a = a;
    D_0070F670[D_0024B170].b = b;
    end += (s32)D_0070F670[D_0024B170].at;
    D_0024B170++;
    if (D_0024B170 < 0x20) {
        D_0070F670[D_0024B170].at = end;
    }
}

/* Shows a text on the loading screen: by its two numbers in one kind of pack, by one number in the other. Then it runs
   a frame.
   File 2 only. */
void LoadingText_Show(u8 id, u8 sub, s32 unused, s32 how) {
    s32 i;
    u8 *a;
    u8 *b;
    s32 k;
    PackHead *head;
    u8 *p;
    LoadingText *w;
    PackRow *row;

    if (how != 2) {
        D_0024B23C = 0;
        D_0024B238 = NULL;
    }
    if (how == 1 && D_4912C8[0] != 0) {
        return;
    }
    select_loading_message_pack(how);
    if (D_0024B23C == 0 || D_0024B238 == NULL) {
        return;
    }
    D_007209B0.on = 1;
    w = &D_007209B0;
    D_00767028[0] = 0x17;
    D_00767040[0] = set_up_font_over_vram(6, D_31388C[0] + 0x2000);
    if (how == 0) {
        head = D_0024B238;
        w->count = head->count;
        p = (u8 *)head + 8;
        w->keys = p;
        p += w->count;
        w->subs = p;
        p += w->count;
        w->names = p;
        p += w->count * 0x40;
        w->texts = p;
        a = w->keys;
        b = w->subs;
        for (i = 0; i < w->count; a++, b++, i++) {
            if (*a == id && *b == sub) {
                break;
            }
        }
        if (!(w->count > i)) {
            return;
        }
        w->index = i;
        Message_CopyDecodedText(w, w->names + w->index * 0x40);
        w->next = (u16 *)expand_glyph_pictures(w->name, w->glyphs);
        set_window_text_jp(w, w->texts + w->index * 0x80);
        expand_glyph_pictures(w->text, w->next);
    } else {
        head = D_0024B238;
        row = (PackRow *)((u8 *)head + head->rows);
        for (k = 0; row->id != id;) {
            k++;
            row++;
            if (k > 0x7E) {
                return;
            }
        }
        for (i = 0; i < 64; i++) {
            w->name[i] = 0;
        }
        for (i = 0; i < 128; i++) {
            w->text[i] = 0;
        }
        decode_ff_xor_message_string(row->name, w->name);
        w->next = (u16 *)expand_glyph_pictures(w->name, w->glyphs);
        decode_ff_xor_message_string(row->title, w->text);
        expand_glyph_pictures(w->text, w->next);
        w->length = 0x80;
    }
    Frame_RunSystemFrames(1);
    D_3137DE[0] = 1;
}

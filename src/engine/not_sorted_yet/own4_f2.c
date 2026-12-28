/* FILE 2 ONLY | engine > not sorted yet > own4_f2.c */
/* More of File 2's own functions (ones with no File 1 twin), each worked out from the machine code: loading picture
   bundles (the cockpit: the on-screen status pictures; init.tex; the demo and select screens' pictures), coding and
   decoding the online profile (Profile_DecodeInPlace, encode_profile_container), room sounds that follow their source,
   a sound effect by mode, counting the cells a text takes on screen, and starting an object's sound stream. Names say
   what each does as far as it is known.
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "drawlist.h"
#include "actor_step.h"
#include "crow_actions.h"
#include "gamedecl.h"
#include "engine_memory_cards_decls.h"
#include "engine_sound_decls.h"
#include "shared_decls.h"
#include "capcom/lobby_a.h"
#include "sdk/libmc2.h"
#include "engine_not_sorted_yet_f2_decls.h"

/* Used by the US and PAL code below only. */
typedef struct {
    u8 unk0[0x7545];
    u8 flag[4];
} FlaggedPlayers;
char *localize_file_name(char *name);

void lz_decompress_halfwords(void *src, void *dst);
void rescache_alloc_load_variantA(s32 id, void *data);
char *strcpy();
s32 copy_sound_source_position(s32 obj, f32 *pos);

extern u8 *gOptionsWorkMemory[];

/* One picture of the init.tex bundle's table, which starts at byte 8: where its packed data is, from the start of the
   bundle. */
typedef struct {
    s32 offset;
    s32 unk4;
} InitTexEntry;

s32 sprintf();
#define LOCALIZED(name) (name)

/* Loads the cockpit pictures (the on-screen status pictures) from data\rom\scene\pit_tex\cockpit.tex as pictures
   0x2600 to 0x2603 (picture numbers in the picture cache, the store of loaded pictures by number), then, unless it is
   in the cache already, the scenario's item picture as 0x2604: from the item_msg folder's file with the scenario's
   number (path pattern D_00247868), or sii_<scenario>.itt from the room archive (pattern D_002478A0) when the game
   reads archives. The scenario's
   loading (scenario_load_f2.c) runs it. Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void load_cockpit_pictures(void) {
    char path[256];
    s32 size;
    u8 *buf = gOptionsWorkMemory[0];
    s32 id = 0x2600;
    u8 *picture;
    u8 *out = (u8 *)((u32)buf + 0x100000);
    char *name;
    s32 i;

    strcpy(path, LOCALIZED(D_00247840));
    name = path;
    /* Read and unpack the bundle (1 MB on in the work memory), and put its four pictures in the cache. */
    if (gfx_decode_image_dispatch(name, buf, 1, 0) != 0) {
        lz_decompress_halfwords(buf, out);
        for (i = 0; i < 4; i++, id++) {
            picture = out + D_0021FAD0[i];
            rescache_alloc_load_variantA(id, picture);
        }
        /* Then the scenario's picture, when it is not in the cache yet. */
        if (rescache_lookup_current(id) == 0) {
            if (gOptionsUseArchives[0] == 0) {
                sprintf(path, D_00247868, D_00247880, gOptionsScenario[0]);
#ifdef VERSION_F2_PAL
                strcpy(path, localize_file_name(path));
#endif
                if (gfx_decode_image_dispatch(name, picture, 1, 0) != 0) {
                    rescache_alloc_load_variantA(id, picture);
                }
            } else {
                sprintf(path, D_002478A0, gOptionsScenario[0]);
#ifdef VERSION_F2_PAL
                strcpy(path, localize_file_name(path));
#endif
                size = gfx_decode_image_dispatch(name, picture, 0x10001, 0);
                lz_decompress_halfwords(picture, out);
                if (size != 0) {
                    rescache_alloc_load_variantA(id, out);
                }
            }
        }
    }
}
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
extern char sSnapPicture[];   /* snap.tm2, the network library's logo */
#ifdef VERSION_F2_US
extern char sEsrbPicture[];   /* esrb.tm2, the age rating */
#endif
#endif

/* Loads the pictures of the init.tex bundle (file name D_002478B0) into the picture cache (the store of loaded
   pictures by number): at most four, numbered from 1, the last one under the number 10 (0xA).
   Runs when the front end's transition screen is set up (init_transition_frontend).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void load_init_tex_pictures(void) {
    char path[256];
    u8 *buf = gOptionsWorkMemory[0];
    /* Code note: added as an integer, as the original does */
    u8 *out = (u8 *)((u32)buf + 0x100000);
    InitTexEntry *p;
    s32 n;
    s32 next;
    s32 i;
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
    u8 *picture;
#endif

    strcpy(path, D_002478B0);
    if (gfx_decode_image_dispatch(path, buf, 1, 0) != 0) {
        n = *(s32 *)(buf + 4);
        next = 1;
        p = (InitTexEntry *)(buf + 8);
        if (n > 4) {
            n = 4;
        }
        for (i = 0; i < n; i++) {
            lz_decompress_halfwords(buf + p++->offset, out);
            if (i == n - 1) {
                next = 0xA;
            }
            rescache_alloc_load_variantA(next++, out);
        }
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
        picture = gOptionsWorkMemory[0];
        if (gfx_decode_image_dispatch(sSnapPicture, picture, 1, 0) != 0) {
            rescache_alloc_load_variantA(5, picture);
        }
#ifdef VERSION_F2_US
        if (gfx_decode_image_dispatch(sEsrbPicture, gOptionsWorkMemory[0], 1, 0) != 0) {
            rescache_alloc_load_variantA(6, picture);
        }
#endif
#endif
    }
}

/* Loads the pictures of another picture bundle (the file D_00247810 names, not init.tex) into the picture cache as
   numbers 1 up: every picture but the bundle's last. Each picture's cache entry is stored in the array given. Nothing
   in the C or the asm calls it by name.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void load_demo_common_pictures(s32 *entries) {
    char path[256];
    u8 *buf = gOptionsWorkMemory[0];
    /* Code note: added as an integer, as the original does */
    u8 *out = (u8 *)((u32)buf + 0x100000);
    s32 n;
    InitTexEntry *p;
    s32 id;
    s32 i;

    strcpy(path, LOCALIZED(D_00247810));
    if (gfx_decode_image_dispatch(path, buf, 1, 0) != 0) {
        n = *(s32 *)(buf + 4);
        p = (InitTexEntry *)(buf + 8);
        id = 1;
        for (i = 0; i < n - 1; i++) {
            lz_decompress_halfwords(buf + p++->offset, out);
            rescache_alloc_load_variantA(id, out);
            *entries = rescache_lookup_current(id);
            id++;
            entries++;
        }
    }
}

/* Unscrambles one part of a memory card save in place (own2_f2.c's top calls them parts; "profile container" is the
   old name) and checks it. After the part's 16-byte header, each 2-byte number is unscrambled with a key that changes
   at every step (it starts from the header's second 2-byte number, and each step works the next key out from the
   last: times 176, 0xB0, then the remainder after dividing by 65,363). The unscrambled numbers added up must equal
   the header's third 2-byte number. Answers 0 when they do, -2 when they do not (the save is damaged). Mode 5 is a
   fixed-length part with an unscrambler of its own. Runs whenever a save part is read from the memory card.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Profile_DecodeInPlace(u8 *buf, s32 len, s32 mode) {
    s32 i;
    u16 key;
    u16 sum;
    s32 n;
    u16 *head = (u16 *)buf;

    if (mode == 5) {
        return unscramble_save_image((u16 *)buf);
    }
    key = head[1];
    /* Code note: the length is taken before the pointer moves and halved after the sum is cleared, as in the
       original */
    n = len - 0x10;
    buf = (u8 *)(head + 8);
    sum = 0;
    n /= 2;
    for (i = 0; i < n; i++) {
        *(u16 *)buf ^= key;
        sum += *(u16 *)buf;
        buf += 2;
        if (key == 0) {
            key = 1;
        }
        key = (key * 0xB0) % 65363;
    }
    return head[2] != sum ? -2 : 0;
}

extern u32 gCharacterCount;
extern u8 gPlayers[];

/* Runs a GAME.BIN update not identified yet (func_543780) on each player whose request switch is on, then turns the
   switch off. Offline (is_session_offline) it does this for every player (switches in D_4747E0); online only for this
   console's own player (its number is the byte at 0x4912BD; switches in D_47BD25). What the update and the switch
   are is not known yet. Runs during a message scene (GamePhase_PlayMessage).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void update_flagged_player_objects(void) {
    u32 i;
    u8 cur;

    if (is_session_offline() == 1) {
        for (i = 0; i < gCharacterCount; i++) {
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
            u8 *flag = &((FlaggedPlayers *)D_4747E0)->flag[i];

            if (*flag != 0) {
                func_543780(gPlayers + i * 0x1100);
                *flag = 0;
            }
#else
            if (D_4747E0[i + 0x7545] != 0) {
                func_543780(gPlayers + i * 0x1100);
                D_4747E0[i + 0x7545] = 0;
            }
#endif
        }
        return;
    }
    cur = *(u8 *)0x4912BD;
    if (D_47BD25[cur] != 0) {
        func_543780(gPlayers + cur * 0x1100);
        D_47BD25[*(u8 *)0x4912BD] = 0;
    }
}


s32 compute_placed_sound_volume_pan(f32 *pos, s32 a, s32 *out1, s32 *out2);

/* Keeps a room sound from sound bank 2 (a set of short sounds loaded together) on its source: starts it at the
   source's position (or with none, and stops following), then every 5 frames (6 times a second) sets its volume and
   pan (how far left or right it sounds) again from where the source is. It is File 2's room sound function for kind 2
   (a sound tied to a thing that can move): the kind table D_0021C9A0 (thingdef.c's D_002170D0) holds it. Runs every
   frame while that sound plays; the player hears it move with its source.
   Code note: pos, the countdown's local and the shared last return are written so the program comes out the same as
   the original.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void update_following_room_sound(u8 *o) {
    f32 pos[3];
    s32 out1;
    s32 out2;
    s32 found;
    s32 t;
    s32 sel = D_00249429;

    found = copy_sound_source_position(*(s32 *)(o + 0x24), pos);
    switch (*(s8 *)(o + 4)) {
    case 0:
        *(s8 *)(o + 4) += 1;
        if (found != 0) {
            attenuate_spatial_sound_and_request(2, o[2], 0, pos, 1, 0, 0);
        } else {
            attenuate_spatial_sound_and_request(2, o[2], 0, NULL, 1, 0, 0);
            *(s8 *)(o + 4) = 2;
        }
        *(s16 *)(o + 8) = 4;
        /* fallthrough */
    case 1:
        t = *(s16 *)(o + 8) - 1;
        *(s16 *)(o + 8) = t;
        if ((s16)t < 0) {
            *(s16 *)(o + 8) = 4;
            if (compute_placed_sound_volume_pan(pos, gSoundFalloffTables[sel], &out1, &out2) != 0) {
                change_bank_sound(2, o[2], 0, out1, out2, 0x2000);
            }
        }
        /* fallthrough */
    case 2:
    default:
        return;
    }
}

extern s16 D_47C270[];
extern s16 D_47C272[];

/* Plays a sound effect from sound bank 1, with no place (request_bank1_sound_no_owner with none): sound 80 or 81
   (0x50, 0x51) in Elimination 3, 1 and 2 (scenarios 27, 29, 30) when switch 0x40000 of the word at 0x48FE70 is on
   (not identified yet); else sound 0 or 1, plus 2 when this console's player's first counter is under 40 percent of
   its second (two 2-byte values at D_47C270 and D_47C272 in the player; what they are is not proven). flag picks the
   sound of each pair. The name's "bank0" does not fit: the sound is from bank 1. Runs while the game waits to leave
   a room (GamePhase_WaitForExitRequest).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void request_bank0_event_sound(s32 flag, s32 unused, u8 who) {
    s32 snd;
    s32 off;
    s32 mode;

    if ((*(s32 *)0x48FE70 & 0x40000) && ((mode = gOptionsScenario[0]) == 0x1B || mode == 0x1D || mode == 0x1E)) {
        if (flag == 0) {
            snd = 0x50;
        } else {
            snd = 0x51;
        }
    } else {
        if (flag == 0) {
            snd = 0;
        } else {
            snd = 1;
        }
        who = *(u8 *)0x4912BD;
        off = who * 0x1100;
        if (100.0f * ((f32) * (s16 *)((u8 *)D_47C270 + off) / (f32) * (s16 *)((u8 *)D_47C272 + off)) < 40.0f) {
            snd += 2;
        }
    }
    request_bank1_sound_no_owner(0, snd);
}

extern u8 gMotionStores[];
s32 sprintf();
s32 decode_motion_file_20_groups();

/* Loads the motions of the character with this id into the shared motion store (gMotionStores), when the id is in the
   list of allowed ids (D_00247710, ended by -1): that is the name's "if allowed". The file is named after the id and
   its place in the list (pattern D_00247720).
   Called when a character's files load (Scenario_LoadCharacterModels).
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: File 2 only.
   Versions: Japanese. */
void load_npc_motion_table_if_allowed(u8 id) {
    char name[128];
    s8 *list;
    u8 *buf;
    s32 i;

    for (i = 0, list = D_00247710; list[i] != -1; i++) {
        if (id == list[i]) {
            break;
        }
    }
    if (D_00247710[i] != -1) {
        buf = gOptionsWorkMemory[0];
        sprintf(name, D_00247720, id, i);
        decode_motion_file_20_groups(buf, gMotionStores, gfx_decode_image_dispatch(name, buf, 0x20001, 0), 0);
    }
}

s32 utf82unicode(u8 **str);

/* Counts the cells (letter places) a text takes on screen: a two-byte (Japanese) letter counts 2, a line break none,
   and the two four-letter tags "<p?>" and "<c?>" (any letter in the third place) none; any other byte counts 1. To
   find a tag it copies "<" and the next three letters, blanks the third, and compares the result with "<p >"
   (D_00231CB8) and "<c >" (D_00231CC0); a tag found is skipped whole. Called when a text's width on screen is
   measured (count_text_cells_by_encoding).
   Name: worked out from what it does.

   Code note: the tag copy reads through an integer address, as the original does.

   Games: File 2 only.
   Versions: Japanese. */
s32 count_text_cells(u8 *str) {
    char tag[8];
    s32 n = 0;
    u8 *text = str;
#ifdef VERSION_F2_PAL
    char *mid;
#else
    char *mid = &tag[2];
#endif
    s32 i;
    u8 c;

    for (;;) {
        c = *text++;
        if (c == 0) {
            break;
        }
        if (c == 0xA) {
            continue;
        }
        /* A two-byte letter: 2 cells. */
        if ((c >= 0x80 && c <= 0x9F) || (c >= 0xE0 && c <= 0xFF)) {
            if (*text++ == 0) {
                break;
            }
            n += 2;
            continue;
        }
        /* A tag: copy the next three letters and skip a <p> or <c>. */
        if (c == '<') {
            tag[0] = c;
            for (i = 1; i < 4; i++) {
                if (text[i - 1] == 0) {
                    break;
                }
                tag[i] = *(u8 *)((s32)text + (i - 1));
            }
            tag[i] = 0;
#ifdef VERSION_F2_PAL
            mid = &tag[2];
#endif
            if (*mid != 0) {
                *mid = ' ';
            }
            if (strcmp(tag, D_00231CB8) == 0) {
                text += 3;
                continue;
            }
            if (strcmp(tag, D_00231CC0) == 0) {
                text += 3;
                continue;
            }
        }
        n++;
    }
    return n;
}

/* Counts the cells (letter places) a text takes on screen, for the text's encoding. With a UTF-8 font (encoding 2): a
   letter the font has counts 1 and one it lacks 2, a control character 2, a line break and the tags "<p?>" and "<c?>"
   (D_00231CB8 "<p >" and D_00231CC0 "<c >", four letters each) none. With any other encoding it is
   count_text_cells. The item notices use it to size their windows to the text. Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 count_text_cells_by_encoding(u8 *str) {
    u8 t;
    s32 n;
    s32 c;
    u8 *text;
    DrawList *font = &gDrawList;
    char tag[8];
    s32 i;
    char *mid;

    if (gDrawList.encoding != 2) {
        return count_text_cells(str);
    }
    text = str;
    n = 0;
#ifndef VERSION_F2_PAL
    mid = &tag[2];
#endif
    /* Each letter, read from UTF-8 (the code of each letter takes 1 to 4 bytes). */
    for (;;) {
        c = utf82unicode(&text);
        if (c == 0) {
            break;
        }
        if (c == 0xA) {
            continue;
        }
        /* A font without its own unicode table: control characters count 2, plain letters 1, and tags none.
           @bug: while a tag is copied, the test meant to stop at a two-byte letter looks at c, which is always "<"
           there, not at t, the letter just read, so it never stops the copy. */
        if (font->unicode == 0) {
            if (c < 0x10) {
                n += 2;
                continue;
            }
            if (c < 0x80) {
                if (c == '<') {
                    tag[0] = c;
                    for (i = 1; i < 4; i++) {
                        if (text[i - 1] == 0) {
                            break;
                        }
                        t = *(u8 *)((s32)text + (i - 1));
                        if ((c >= 0x80 && c <= 0x9F) || (c >= 0xE0 && c <= 0xFF)) {
                            break;
                        }
                        tag[i] = t;
                    }
                    tag[i] = 0;
#ifdef VERSION_F2_PAL
                    mid = &tag[2];
#endif
                    if (*mid != 0) {
                        *mid = ' ';
                    }
                    if (strcmp(tag, D_00231CB8) == 0) {
                        text += 3;
                        continue;
                    }
                    if (strcmp(tag, D_00231CC0) == 0) {
                        text += 3;
                        continue;
                    }
                }
                n++;
                continue;
            }
        } else {
            /* A unicode font: only the tags are skipped here. */
            if (c < 0x80 && c == '<') {
                tag[0] = c;
                for (i = 1; i < 4; i++) {
                    if (text[i - 1] == 0) {
                        break;
                    }
                    tag[i] = *(u8 *)((s32)text + (i - 1));
                }
                tag[i] = 0;
#ifdef VERSION_F2_PAL
                mid = &tag[2];
#endif
                if (*mid != 0) {
                    *mid = ' ';
                }
                if (strcmp(tag, D_00231CB8) == 0) {
                    text += 3;
                    continue;
                }
                if (strcmp(tag, D_00231CC0) == 0) {
                    text += 3;
                    continue;
                }
            }
        }
        /* A letter the font has counts 1, one it lacks 2. */
        n += is_glyph_in_range(font, lookup_font_codepoint(font, c)) == 0 ? 2 : 1;
    }
    return n;
}

typedef struct F2SoundSlot {
    s8 unk0;
    s8 unk1;
    u8 unk2;
    s8 unk3;
    char pad4[0x20];
    s32 unk24;
    char pad28[4];
    f32 pos[4];
} F2SoundSlot;

extern F2SoundSlot gRoomSounds[];

/* File 2's RoomSounds_EndAndClear, for leaving the room: each of the four active slots whose sound does not loop plays
   its end sound (the next sound, id + 1) at its place (a fixed place, the slot's own position or the position of the
   object it follows); then the table (240 bytes, 0xF0: four 60-byte slots) is cleared. Runs when the player
   leaves a room (GamePhase_WaitForExitRequest). Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void RoomSounds_EndAndClearF2(void) {
    f32 pos[4];
    s32 i;
    F2SoundSlot *s;
    s32 k;

    for (i = 0; i < 4; i++) {
        s = &gRoomSounds[i];
        if (s->unk0 != 0 && s->unk1 == 0) {
            k = s->unk3;
            /* Kind 0: at the object it was tied to, or at its own place. */
            if (k == 0) {
                if (s->unk24 != 0) {
                    attenuate_spatial_sound_and_request(2, s->unk2 + 1, 0, (f32 *)(s->unk24 + 8), 1, 0,
                                                                          0);
                } else {
                    attenuate_spatial_sound_and_request(2, s->unk2 + 1, 0, s->pos, 1, 0, 0);
                }
            } else if ((s8)k == 2) {
                /* Kind 2: at its source's current place, when it still has one. */
                if (copy_sound_source_position(s->unk24, pos) != 0) {
                    attenuate_spatial_sound_and_request(2, s->unk2 + 1, 0, pos, 1, 0, 0);
                } else {
                    attenuate_spatial_sound_and_request(2, s->unk2 + 1, 0, 0, 1, 0, 0);
                }
            }
        }
    }
    memset(gRoomSounds, 0, 0xF0);
}


/* Scrambles one part of a memory card save in place before it is written (Profile_DecodeInPlace undoes it). Steps:
   fill the 16-byte header with random bytes, then set its first 2-byte number to 0x9012 (over the first two random
   bytes); add up each 2-byte number of the rest into the header's third 2-byte number (the check number) and scramble
   it with the key that changes at every step, starting from the header's second 2-byte number. Mode 5 has a
   scrambler of its own. Runs when the player saves (fill_and_sign_save_image, write_and_sign_save_part,
   verify_and_restore_save_block).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void encode_profile_container(u8 *buf, s32 len, s32 mode) {
    s32 k;
    u8 *p = buf;
    u16 *head = (u16 *)buf;
    s32 left = len;
    u16 r;
    u16 key;
    u16 *sum;
    s32 n;
    s32 i;

    if (mode == 5) {
        scramble_save_image((u16 *)buf);
        return;
    }
    for (k = 0; k < 16; k++) {
        r = random_number(1);
        *p++ = r;
        left--;
    }
    head[0] = 0x9012;
    buf = p;
    sum = head + 2;
    *sum = 0;
    /* Code note: the counter is cleared before the key is read, as in the original */
    i = 0;
    key = head[1];
    n = left / 2;
    for (; i < n; i++) {
        *sum += *(u16 *)buf;
        *(u16 *)buf ^= key;
        buf += 2;
        if (key == 0) {
            key = 1;
        }
        key = (key * 0xB0) % 65363;
    }
}

s32 compute_placed_sound_volume_pan();

/* Starts the sound stream with this id (0 to 199, 0xC7; a higher id plays 0) on channel ch + 1 for the object o, from
   a voice slot: a player character (its type, byte 2, is 0) uses the slot of its own number (byte 3), anything else
   slot 4. It sets the channel's level from the object's distance: a third of it when the 2-byte number 482 bytes
   (0x1E2) into the object differs from the same number in this console's player (what that number is is not known
   yet). Out: 0, or -1 when the slot is off, the id is negative
   or the channel is busy. The game uses it for a character's or object's voice. Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 start_object_stream(u8 *o, s32 ch, s32 id) {
    s32 level;
    s32 pan;
    s32 st;
    s32 slot;

    if (id < 0) {
        return -1;
    }
    slot = 4;
    if (o[2] == 0) {
        slot = o[3];
    }
    if (D_48C001[slot] == 0) {
        return -1;
    }
    if (id > 0xC7) {
#ifdef VERSION_F2_PAL
        return -1;
#else
        id = 0;
#endif
    }
    st = query_stream_channel(ch + 1, 0);
    if (st == 1 || st == 2) {
        return -1;
    }
    if (request_stream_or_prior_transition(ch + 1, id, slot + 5) == 0) {
        if (compute_placed_sound_volume_pan(o + 0x38, D_0021C954[0], &level, &pan) == 0) {
            set_stream_channel_level(ch + 1, 0);
        } else {
            if (*(u16 *)(o + 0x1E2) != *(u16 *)((u8 *)D_47BF12 + *(u8 *)0x4912BD * 0x1100)) {
                level = level / 3;
            }
            set_stream_channel_level(ch + 1, level);
        }
    }
    return 0;
}

s32 sprintf();

extern char D_002478D0[];
void set_current_asset_registry_key(s32 key);

/* Loads the pictures of the select screen's picture bundle (the file D_002478D0 names) into the picture cache as
   numbers 0x4200 up, and stores each one's cache entry in the array given.
   Called when the select screen's pictures load.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void load_select_pictures(s32 unused, s32 *entries) {
    u8 *buf;
    u8 *out;
    InitTexEntry *p;
    s32 offset;
    s32 n;

    set_current_asset_registry_key(0x4200);
    buf = gOptionsWorkMemory[0];
    out = (u8 *)((u32)buf + 0x100000); /* match: added as an integer, so the constant is built in a register first */
    if (gfx_decode_image_dispatch(LOCALIZED(D_002478D0), buf, 1, 0) != 0) {
        s32 i; /* match: declared here, and offset kept apart, or i and n swap registers */

        p = (InitTexEntry *)(buf + 8);
        n = *(s32 *)(buf + 4);
        for (i = 0; i < n; i++) {
            offset = p++->offset;
            lz_decompress_halfwords(buf + offset, out);
            rescache_alloc_load_variantA(0x4200 + i, out);
            *entries++ = rescache_lookup_current(0x4200 + i);
        }
    }
}

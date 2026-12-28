/* BOTH GAMES | engine > starting up > scenario.c */
/* Loading a scenario's files when a scenario or room starts: its sound banks (the sets of sound effects and voices),
   the environment and movie archives (big files holding many), the room's lighting, scripts (the room's events),
   computer-run characters (NPCs), messages, routes and enemy placements, the lobby's pictures and the characters'
   speech. Each loader reads loose files or, in the release, the archives (gOptions.useArchives).
   Games: Both games.
   Versions: Japanese. */
#include "common.h"
#include "world_state.h"
#include "options.h"
#include "cri.h"
#include "object.h"
#include "collection_f2.h"
#include "gamedecl.h"
#include "caterpillar_init_f1.h"
#include "game_setup.h"
#include "engine_files_and_disc_decls.h"
#include "engine_sound_decls.h"
#include "engine_starting_up_decls.h"
#include "game_items_decls.h"
#include "game_items_inventory_decls.h"
#include "game_scripts_decls.h"
#include "offline_mode_decls.h"
#include "sce.h"
#include "src/engine/memory_cards/save_work.h"
#include "partner_ai_file2.h"
#include "engine_starting_up_types.h"
#include "online_lobby_network_settings_decls.h"

/* Used by the US and PAL code below only. */
extern char *gLanguageBinSuffixes[];
char *localize_file_name(char *name);   /* adds the language to a file name */




extern VoicePt *D_00306638[];     /* (Options.voice) */
s32 request_voice_archive_member(s32 player, s32 kind);

typedef struct {
    s32 a;              /* 0x00 */
    s32 b;
    s32 c;
    s32 type;           /* 0x0C */
    f32 pos[3];         /* 0x10 */
    s32 unk1C;
    s32 d;              /* 0x20 */
    s32 mode;           /* 0x24: 0-2 */
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 unk34[4];       /* 0x34 */
    s32 unk44;
    s32 unk48;
    s32 unk4C;
    s32 unk50;
} NpcEntry;

extern NpcSet gNpcRecords[0x40];
void flMemcpy(void *dst, void *src, s32 size);
void decode_npc_set_file_to_spawns(void);
void rescache_alloc_load_variantA(s32 tex, s32 addr);
void refresh_spk_spm_resource_tables(void);

/* Does nothing (left empty in the release). Scenario_LoadData calls it while a scenario loads; the call stays because
   the original makes it.
   Games: Both games.
   Versions: Japanese. */
void func_001AB970(u16 scenario) {
}

/* Loads the scenario's shared sound bank (the file "s<scenario>_com": the sound effects every room of the scenario
   uses) into sound bank place 1. It ignores its argument and uses the running scenario (gOptions.scenario).
   Scenario_LoadData runs it while a scenario loads.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void load_scenario_common_sound_bank_slot1(u16 scenario) {
    char name[128];

    sprintf(name, D_00238638, gOptions.scenario);
    read_snd_file_and_install_bank(name, 1);
}

/* Loads the room's lights and fog, from loose files or the archive: the .lig file (its lights), handed to the game
   program's RoomLightSet_Load (func_67FB70), then the .fog file, handed to RoomLight_Load (func_680090); then it sets
   up the default lights (func_6814A0, instantiate_default_lighting_handles). Msg_LoadResources runs it when a message
   or scene reloads the room; you see the room lit as it should be.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void load_room_lighting(void) {
    char name[256];
    u8 *buf = (u8 *)gOptions.workMemory;
    Options *opt = &gOptions;
    s32 n;
    char *path;

    /* Loose files: the light sets, then the lights. */
    if (gOptions.useArchives == 0) {
        sprintf(name, D_00238910, D_00238930, opt->scenario, opt->scenario, opt->room, opt->roomVariant);
        path = name;
        n = gfx_decode_image_dispatch(path, buf, 1, 0);
        if (n > 0) {
            func_67FB70(buf, n);
        }
        sprintf(name, D_00238950, D_00238970, opt->scenario, opt->scenario, opt->room, opt->roomVariant);
        n = gfx_decode_image_dispatch(path, buf, 1, 0);
        if (n > 0) {
            func_680090(buf, n);
        }
    } else {
        /* The archive: the same two files. */
        sprintf(name, D_00238990, opt->scenario, opt->room, opt->roomVariant);
        n = read_room_file(name, buf);
        if (n != 0) {
            func_67FB70(buf, n);
        }
        sprintf(name, D_002389B0, opt->scenario, opt->room, opt->roomVariant);
        n = read_room_file(name, buf);
        if (n != 0) {
            func_680090(buf, n);
        }
    }
    func_6814A0();
}

/* Opens the scenario's environment archive ("s<scenario>env.afs": one big file holding many of the scenario's files) as
   part 4 of the disc's archives, so later loads can read files from it by name. Scenario_LoadData runs it while a
   scenario loads; the demo scenes too.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void load_scenario_env_archive(s32 scenario) {
    char name[16];

    sprintf(name, D_002319D0, scenario);
    load_nested_archive_partition(name, D_00294C80, 4, 1);
}

#pragma push
#pragma opt_propagation off
/* Loads voice set `kind` (one character's spoken lines, the file "vo001<kind>.afs") from the sound archive into
   player's own voice area and waits until it is in: 1 when loaded, 0 when the file is not in the archive. The sound
   library loads it as part player + 5 of its list of loaded parts (one part per player; a part is one file the library
   keeps open). load_voice_archive_slot runs it when a scenario loads its characters' voices.
   Name: worked out from what it does.
   match: the size kept in a local, with opt_propagation off, keeps the original's multiply for the area's place.
   Games: Both games.
   Versions: Japanese. */
s32 request_voice_archive_member(s32 player, s32 kind) {
    char name[256];
    s32 fid;
    s32 pt;
    s32 size;

    sprintf(name, D_00231A08, kind);
    fid = lookup_sound_archive_name(name);
    if (fid < 0) {
        return 0;
    }
    pt = player + 5;
    size = sizeof(VoicePt);
    ADXF_LoadPtFromAfsNw(pt, 3, fid, (void *)((s32)D_00306638[0] + size * player));
    while (ADXF_GetPtStat(pt) != 3) {
    }
    return 1;
}
#pragma pop

#ifdef VERSION_F2
s32 func_34E4B0(u16 scenario);

/* Opens the scenario's movie archive "BIN/<n>.dat" (the file holding the scenario's movies) as part 2 of the disc's
   archives and waits until it is open. n is the scenario's place in File 2's scenario list (func_34E4B0), 1 to 5;
   nothing happens for any other number. Scenario_LoadData and the demo scenes run it while a scenario loads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void load_scenario_movie_archive(void) {
    char name[16];
    s32 n = func_34E4B0(gOptions.scenario);

    if (n <= 0 || n > 5) {
        return;
    }
    sprintf(name, D_0023DA28, n);
    begin_filename_AFS_load_using_shared_aligned_scratch_mode_zero(2, name, 0, D_541120);
    while (ADXF_GetPtStat(2) != 3) {
    }
}
#elif defined(VERSION_F1_PAL)
s32 func_0034B080(u16 scenario);
extern const char kMovieArchiveName[];      /* "BIN/%02d.dat" */

/* The scenario's movie archive: partition 2, named by the scenario's place in the scenario list.
   Games: File 1 only.
   Versions: The PAL release only. */
void load_scenario_movie_archive(void) {
    char name[16];

    sprintf(name, kMovieArchiveName, func_0034B080(gOptions.scenario));
    begin_filename_AFS_load_using_shared_aligned_scratch_mode_zero(2, name, 0, D_0035C580);
    while (ADXF_GetPtStat(2) != 3) {
    }
}
#else
/* Opens the scenario's movie archive ("movie<scenario>.afs", the file holding the scenario's movies) as part 2 of the
   disc's archives. Scenario_LoadData and the demo scenes run it while a scenario loads.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void load_scenario_movie_archive(void) {
    char name[16];

    sprintf(name, D_002319E0, gOptions.scenario);
    load_nested_archive_partition(name, D_0035C580, 2, 2);
}
#endif

/* Loads the scenario's script (the file "r<scenario>.evb": the events its rooms run), from loose files or the archive.
   The file name holds only the scenario's number, so it is one script for every room. When the file is found the game
   program's Script_LoadRoomScript (func_0065A370) takes it in; when it is missing Script_ResetRunner (func_0065A2B0)
   clears the script runner. Scenario_LoadData and Scenario_LoadAllResources run it while a scenario loads.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese. */
// src: PAL-SERVER 0x001D3240 GUESS (confidence: high)
void load_room_script(void) {
    char name[128];
    Options *opt = &gOptions;
    u8 *buf = gOptions.script;

    if (gOptions.useArchives == 0) {
        sprintf(name, D_00238650, D_00238660, opt->scenario);
        if (gfx_decode_image_dispatch(name, buf, 1, 0) > 0) {
            func_0065A370();
        } else {
            func_0065A2B0();
        }
    } else {
        sprintf(name, D_00238678, opt->scenario);
        if (read_room_file(name, buf) != 0) {
            func_0065A370();
        } else {
            func_0065A2B0();
        }
    }
}

/* Loads the scenario's offline script (the file "r<scenario>.sgl", read only when offline) into the offline program's
   memory, then hands it to two of SINGLE.BIN's functions (func_008263B0, then func_00825E30 with 2; what they do is not
   known yet). With no file it marks the area empty (first word 0). Scenario_LoadData and Scenario_LoadAllResources run
   it while a scenario loads.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void load_single_player_script(void) {
    char name[128];
    Options *opt = &gOptions;
    s32 *buf;
    s32 n;

    if (is_session_offline() == 0) {
        return;
    }
    buf = D_008534C0;
    if (gOptions.useArchives == 0) {
        sprintf(name, D_00238688, D_002386A0, opt->scenario);
        n = gfx_decode_image_dispatch(name, buf, 1, 0);
    } else {
        sprintf(name, D_002386B8, opt->scenario);
        n = read_room_file(name, buf);
    }
    if (n <= 0) {
        buf[0] = 0;
        return;
    }
    func_008263B0();
    func_00825E30(2);
}

/* A position, copied as one block. */
typedef struct {
    f32 x, y, z;
} NpcPos;

/* Reads the scenario's NPC file ("r<scenario>.npc": where each computer-run character stands and what it does) into the
   64 NPC records, gNpcRecords. The file holds groups of entries; each entry fills one record, with the fields of its
   mode. Scenario_LoadData and Scenario_LoadAllResources run it while a scenario loads; you then see those characters in
   the rooms.
   Name: worked out from what it does (first given by a fan's label list).

   Code note: the record is written by its number, and only the per-mode fields through s (a second name for the same
   record), as the original does.

   Games: Both games.
   Versions: Japanese. */
void decode_npc_set_file_to_spawns(void) {
    NpcEntry *e;
    char name[256];
    u32 *grp;
    u32 ngroups;
    u32 count;
    u32 *file = (u32 *)gOptions.workMemory;
    u32 g;
    u32 j;
    u32 k;
    NpcSet *s;
    s32 *params;

    if (gOptions.useArchives == 0) {
        sprintf(name, D_002388D0, D_002388E0, gOptions.scenario);
        if (gfx_decode_image_dispatch(name, file, 1, 0) <= 0) {
            return;
        }
    } else {
        sprintf(name, D_002388F8, gOptions.scenario);
        if (read_room_file(name, file) == 0) {
            return;
        }
    }
    /* For each group, each entry, at most 64 in all. */
    ngroups = (u32)(file[0] >> 1) >> 2;
    for (k = 0, g = 0; g < ngroups; g++) {
        grp = (u32 *)((u8 *)file + file[g * 2]);
        count = grp[0];
        for (j = 0; j < count; j++, k++) {
            if (k >= 0x40) {
                break;
            }
            e = (NpcEntry *)((u8 *)grp + grp[1 + j]);
            s = &gNpcRecords[k];
            /* The fields every mode has: kind, place, flags. */
            gNpcRecords[k].a = e->a;
            gNpcRecords[k].b = e->b;
            gNpcRecords[k].c = e->c;
            gNpcRecords[k].d = e->d;
            gNpcRecords[k].type = e->type;
            gNpcRecords[k].mode = e->mode;
            *(NpcPos *)gNpcRecords[k].pos = *(NpcPos *)e->pos;
            gNpcRecords[k].unk14 = e->unk1C;
            gNpcRecords[k].unk16 = e->unk48;
            gNpcRecords[k].flags2 = e->unk4C;
            gNpcRecords[k].unk1E = 0;
            gNpcRecords[k].unk34 = e->unk50;
            gNpcRecords[k].unk28 = -1;
            gNpcRecords[k].unk30 = -1;
#ifdef VERSION_F2
            if (gNpcRecords[k].type != 0x37 && gNpcRecords[k].type != 0x2F) {
                gNpcRecords[k].mode = e->mode = 0;
            }
            if (gNpcRecords[k].flags2 & 0x10) {
                gNpcRecords[k].unk7 |= 0x10;
            }
#else
            if (gNpcRecords[k].type != 0x1D) {
                gNpcRecords[k].mode = e->mode = 0;
            }
#endif
            /* The fields of the entry's mode (only some kinds keep their mode; the others are made mode 0). */
            switch (e->mode) {
            case 0:
                s->unk54 = e->unk2C;
                s->unk56 = e->unk30;
                s->unk58 = e->unk28;
                s->unk1F = e->unk34[0];
                break;
            case 1:
                s->unk58 = e->unk28;
                break;
            case 2:
                params = s->unk5C;
                flMemcpy(params, e->unk34, 4);
                s->unk6C = e->unk44;
                s->unk58 = e->unk28;
                s->unk1A = params[0];
                break;
            }
        }
    }
}

/* Loads the sound bank (set of sounds) of the weapon in a character's hand into slot kind + 8, and the weapon's
   motions (func_00682750), waiting until they are in. Nothing when the hand is empty (0xFF) or the weapon has no bank.
   Runs as a scenario's resources load and when the play message ends.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void load_actor_weapon_sound_bank_sync(DrawObjFull *obj) {
    char name[128];
    s32 item = obj->handItem;
    s32 w;

    if (item != 0xFF) {
        w = func_00584790(item);
        if (w != -1) {
            func_00682750(obj->kind, w);
            sprintf(name, D_002385D8, w);
            read_snd_file_and_install_bank(name, obj->kind + 8);
        }
    }
}

/* Loads the sound bank of the weapon in a character's hand into slot kind + 8, and the weapon's motions, as
   load_actor_weapon_sound_bank_sync does, but without waiting (enqueue_sound_bank_load). Runs when a character takes a
   new item in hand.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void queue_actor_weapon_sound_bank(DrawObjFull *obj) {
    char name[128];
    s32 item = obj->handItem;
    s32 w;

    if (item != 0xFF) {
        w = func_00584790(item);
        if (w != -1) {
            func_00682750(obj->kind, w);
            sprintf(name, D_002385D8, w);
            enqueue_sound_bank_load(name, obj->kind + 8);
        }
    }
}

/* Loads a character's voice sound bank (the file "pl<character>_voi": the grunts and cries the character makes) into
   sound bank place 4 + the character's slot number (kind), so each character has its own. Scenario_LoadAllResources
   runs it while a scenario loads.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void load_actor_voice_bank_slot4_plus(DrawObjFull *obj) {
    char name[128];

    sprintf(name, D_00238618, obj->character);
    read_snd_file_and_install_bank(name, obj->kind + 4);
}

/* Loads the scenario's messages (the text shown on screen) from the file named by the scenario: "r<scenario>.bin" for
   language 0, "r<scenario>u.bin" for the others. With no file it marks the messages empty (first word 0).
   Scenario_LoadAllResources runs it while a scenario loads.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void load_scenario_message_binary(void) {
    char name[128];
    Options *opt = &gOptions;
    s32 *buf = gOptions.message;

    if (gOptions.useArchives == 0) {
#ifdef VERSION_F1_PAL
        sprintf(name, D_002386C8, opt->scenario, gLanguageBinSuffixes[opt->language]);
#else
        if (gOptions.language == 0) {
            sprintf(name, D_002386C8, D_002386E0, opt->scenario);
        } else {
            sprintf(name, D_002386F8, D_002386E0, opt->scenario);
#ifdef VERSION_F2_PAL
            strcpy(name, localize_file_name(name));
#endif
        }
#endif
        if (gfx_decode_image_dispatch(name, buf, 1, 0) <= 0) {
            *buf = 0;
        }
    } else {
#ifdef VERSION_F1_PAL
        sprintf(name, D_00238708, opt->scenario, gLanguageBinSuffixes[opt->language]);
#else
        if (gOptions.language == 0) {
            sprintf(name, D_00238708, opt->scenario);
        } else {
            sprintf(name, D_00238718, opt->scenario);
#ifdef VERSION_F2_PAL
            strcpy(name, localize_file_name(name));
#endif
        }
#endif
        if (read_room_file(name, buf) <= 0) {
            *buf = 0;
        }
    }
}

/* Loads the scenario's route file ("r<scenario>.rtp": the paths characters walk) into its memory area (gOptions.rtp).
   Scenario_LoadAllResources runs it while a scenario loads.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void load_scenario_rtp_route_buffer(void) {
    char name[48];

    if (gOptions.useArchives == 0) {
        sprintf(name, D_002388A0, gOptions.scenario);
    } else {
        sprintf(name, D_002388C0, gOptions.scenario);
    }
    gfx_decode_image_dispatch(name, gOptions.rtp, 0x10001, 0);
}

/* Loads the scenario's enemy placements (the file "r<scenario>.epp": where enemies start). With no file it marks the
   list empty (first byte -1, no enemies). Scenario_LoadAllResources runs it while a scenario loads.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void load_scenario_enemy_placement_epp(void) {
    char name[256];
    s8 *buf = gOptions.emSet;

    sprintf(name, D_002389C8, D_002389E0, gOptions.scenario);
    if (gfx_decode_image_dispatch(name, buf, 0x10001, 0) <= 0) {
        *buf = -1;
        return;
    }
}

#ifdef VERSION_F2
#define FILE_PICS 24    /* File 2 has more */
#else
#define FILE_PICS 16
#endif

/* Loads the online lobby's pictures (16 in File 1, 24 in File 2; gLobbyPictureFiles names them) into the picture store
   (the cache of loaded pictures; the lobby's pictures are numbers 0x4000 on, 16,384 on) when they are not there yet. It
   first loads one other resource (func_5998C0, load_single_resource). The lobby runs it as it starts; you then see the
   lobby's pictures.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void load_missing_lobby_textures(void) {
    s32 buf;
    s32 i;

    func_5998C0();
    buf = gOptionsWorkMemory[0];
    for (i = 0; i < FILE_PICS; i++) {
        if (!rescache_lookup_current(0x4000 + i)) {
#ifdef VERSION_F2_PAL
            s32 read;

            switch (i) {
            case 0:             /* the pictures with words on them */
            case 2:
            case 4:
            case 5:
            case 8:
            case 22:
                read = gfx_decode_image_dispatch(localize_file_name(gLobbyPictureFiles[i]), (void *)buf, 0x10001, 0);
                break;
            default:
                read = gfx_decode_image_dispatch(gLobbyPictureFiles[i], (void *)buf, 0x10001, 0);
                break;
            }
            if (read) {
                rescache_alloc_load_variantA(0x4000 + i, buf);
            }
#else
            if (gfx_decode_image_dispatch(gLobbyPictureFiles[i], (void *)buf, 0x10001, 0)) {
                rescache_alloc_load_variantA(0x4000 + i, buf);
            }
#endif
        }
    }
}

/* Loads the picture of the lobby room the player picked ("lobby_r<number>.tm2"; the number comes from the scenario
   list, func_34B0C0 of c) into the picture store's place right after the lobby's own pictures, replacing the one there.
   The arguments a and b are not used. load_lobby_scene_files runs it when the lobby's scene loads.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void replace_lobby_room_texture_key(s32 a, s32 b, s32 c) {
    char name[128];
    s32 buf;

    sprintf(name, D_00238D20, func_34B0C0(c));
    buf = gOptionsWorkMemory[0];
    if (rescache_lookup_current(0x4000 + FILE_PICS)) {
        release_assets_by_key_range(0x4000 + FILE_PICS, 1);
        flCompact();
    }
    if (gfx_decode_image_dispatch(name, (void *)buf, 0x10001, 0)) {
        rescache_alloc_load_variantA(0x4000 + FILE_PICS, buf);
    }
}

/* Loads the pictures of up to four players (list holds four numbers into gLobbyPlayerPictureFiles; -1 for none) into
   the picture store's places after the lobby room picture, one place per player. The arguments a and b are not used.
   take_match_characters runs it when the players of an online game are known; you see their faces.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void load_lobby_player_textures(s32 a, s32 b, s8 *list) {
    s32 buf = gOptionsWorkMemory[0];
    s32 i = 0;
    s8 *p;

    for (p = list; i < 4; i++, p++) {
        if (*p >= 0) {
            if (gfx_decode_image_dispatch(gLobbyPlayerPictureFiles[*p], (void *)buf, 0x10001, 0)) {
                rescache_alloc_load_variantA(0x4001 + FILE_PICS + i, buf);
            }
        }
    }
}

/* Loads the status screen's pictures: it reads the packed file "cockpit.tex", unpacks it, and puts its 4 pictures into
   the picture store from place 0x2600 (9,728) on. Then it loads the scenario's item pictures ("sii_<scenario>") into
   the places after them. Scenario_LoadAllResources runs it while a scenario loads.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void StatusScreen_LoadTextures(void) {
    char name[256];
    s32 buf = gOptions.workMemory;
    s32 tex = 0x2600;
    s32 out = buf + 0x100000;
    s32 i;

    strcpy(name, D_002384F0);
    if (gfx_decode_image_dispatch(name, (void *)buf, 1, 0) == 0) {
        return;
    }
    lz_decompress_halfwords(buf, out);
    for (i = 0; i < 4; i++) {
        rescache_alloc_load_variantA(tex, out + D_00218E50[i]);
        tex++;
    }
    if (gOptions.useArchives == 0) {
        sprintf(name, D_00238518, D_00238530, gOptions.scenario);
        load_texture_file_by_id(name, tex, 1);
        return;
    }
    sprintf(name, D_00238550, gOptions.scenario);
    load_texture_file_by_id(name, tex, 0x10001);
}

/* gOptions.speech: from SPK_FILES each player's sp file and, in place 4, the shared one; from SPM_FILES the same for
   the spm files. */
#define SPK_FILES 0x6000
#define SPK_FILE_SIZE 0x12800
#define SPM_FILES 0x5C000
#define SPM_FILE_SIZE VER(0x5C00, 0x8000)
#define SPEECH_LANGUAGE
#define ADD_SPEECH_LANGUAGE(name)

#ifndef VERSION_F2
#define CLEAR_SPEECH(buf, size)
/* Loads the room's speech files (the lines the characters say in this room) for the scene variant
   Room_GetSpeechVariant picks: each character's sp file and spm file, then the shared ones (place 4), into their fixed
   places in gOptions.speech, and binds their tables. Room_ReloadResources runs it as a room's resources load. Nothing
   happens when the variant has not changed; otherwise it first clears the speech work pools
   (reset_scene_auxiliary_work_pools) and stops there when the room has no variant (below 0).
   Name: worked out from what it does.

   How the games differ: File 2's copy loads an NPC partner's own file, leaves a character without speech when its file
   is missing or too big, and limits the size of the shared files.

   Code note: the place is a number, not a pointer, so `buf + 0x4A000` builds the constant in a register of its own;
   `path` is a second name for the name text, which the original keeps in a saved register across the decode calls.

   Games: File 1 only.
   Versions: Japanese. */
void refresh_spk_spm_resource_tables(void) {
    char name[128];
    s32 i;
    u32 buf;
    Options *o = &gOptions;
    s32 v = Room_GetSpeechVariant();
    char *path;

    if (gWorldState.speechPlayed == v) {
        return;
    }
    reset_scene_auxiliary_work_pools();
    if (v < 0) {
        return;
    }
    /* Each character's sp file, then the common one (place 4). */
    for (buf = (u32)gOptions.speech + SPK_FILES, i = 0, path = name; i < (s32)gCharacterCount;
         i++, buf += SPK_FILE_SIZE) {
        CLEAR_SPEECH(buf, SPK_FILE_SIZE);
        if (gOptions.useArchives == 0) {
            sprintf(name, D_00238760, o->scenario, o->scenario, v, gPlayers[i].character);
        } else {
            sprintf(name, D_00238790, o->scenario, v, gPlayers[i].character);
        }
        ADD_SPEECH_LANGUAGE(name);
        if (gfx_decode_image_dispatch(path, (u8 *)buf, 0x10001, 0) > 0) {
            bind_actor_or_common_spk_subtables((u8 *)buf, 0, i);
        }
    }
    buf = (u32)gOptions.speech + SPK_FILES;
    CLEAR_SPEECH(buf + 4 * SPK_FILE_SIZE, SPK_FILE_SIZE);
    if (gOptions.useArchives == 0) {
        sprintf(name, D_002387B0, o->scenario, o->scenario, v);
    } else {
        sprintf(name, D_002387E0, o->scenario, v);
    }
    ADD_SPEECH_LANGUAGE(name);
    if (gfx_decode_image_dispatch(path, (u8 *)(buf + 4 * SPK_FILE_SIZE), 0x10001, 0) > 0) {
        bind_actor_or_common_spk_subtables((u8 *)(buf + 4 * SPK_FILE_SIZE), 0, 4);
    }
    /* Each character's spm file, then the common one. */
    for (i = 0, buf = (u32)gOptions.speech + SPM_FILES; i < (s32)gCharacterCount; i++, buf += SPM_FILE_SIZE) {
        CLEAR_SPEECH(buf, SPM_FILE_SIZE);
        if (gOptions.useArchives == 0) {
            sprintf(name, D_00238800, o->scenario, o->scenario, v, gPlayers[i].character);
        } else {
            sprintf(name, D_00238830, o->scenario, v, gPlayers[i].character);
        }
        ADD_SPEECH_LANGUAGE(name);
        if (gfx_decode_image_dispatch(path, (u8 *)buf, 0x10001, 0) > 0) {
            bind_actor_or_common_spk_subtables((u8 *)buf, 1, i);
        }
    }
    buf = (u32)gOptions.speech + SPM_FILES;
    CLEAR_SPEECH(buf + 4 * SPM_FILE_SIZE, SPM_FILE_SIZE);
    if (gOptions.useArchives == 0) {
        sprintf(name, D_00238850, o->scenario, o->scenario, v);
    } else {
        sprintf(name, D_00238880, o->scenario, v);
    }
    ADD_SPEECH_LANGUAGE(name);
    if (gfx_decode_image_dispatch(path, (u8 *)(buf + 4 * SPM_FILE_SIZE), 0x10001, 0) > 0) {
        bind_actor_or_common_spk_subtables((u8 *)(buf + 4 * SPM_FILE_SIZE), 1, 4);
    }
    gWorldState.speechPlayed = v;
}
#else
#ifdef VERSION_F2_PAL
#define SPEECH_PTR u8 *
#define SHARED_FILE(buf, size) (buf + 4 * (size))
#else
#define SPEECH_PTR u32
#define SHARED_FILE(buf, size) ((u8 *)(buf + 4 * (size)))
#endif
/* Loads the room's speech files as File 1's copy above does, with three changes. An NPC partner (a character with an
   NPC model) loads its own file, character + 9, except model 0x5B, which uses the character's. A character file that is
   missing or bigger than its place leaves that character without speech. The shared files load only when smaller than
   48 KB (sp, 0xC000 bytes) and 32 KB (spm, 0x8000 bytes). Room_ReloadResources runs it as a room's resources load.
   Name: worked out from what it does.

   How the games differ: File 1's copy has none of these three changes.

   Code note: the second character loop has its own counter, place and pointer (the original keeps them in other saved
   registers than the first loop's); the NPC model test reads a 16-bit copy.

   Games: File 2 only.
   Versions: Japanese. */
void refresh_spk_spm_resource_tables(void) {
    char name[128];
    char *path;
    s32 i;
    SPEECH_PTR buf;
    Options *o = &gOptions;
    s32 v = Room_GetSpeechVariant();
    u8 *kind;
    s32 ch;
    s32 n;
    u8 *kind2;
    u32 spm;
    s32 j;
    u16 model;

    if (gWorldState.speechPlayed == v) {
        return;
    }
    reset_scene_auxiliary_work_pools();
    if (v < 0) {
        return;
    }
    for (buf = (SPEECH_PTR)gOptions.speech + SPK_FILES, i = 0, path = name; i < (s32)gCharacterCount;
         i++, buf += SPK_FILE_SIZE) {
        if ((model = gPlayers[i].npcModel) != 0) {
            if (model == 0x5B) {
                kind = &gPlayers[i].character;
                ch = *kind;
            } else {
                kind = &gPlayers[i].character;
                ch = *kind + 9;
            }
        } else {
            kind = &gPlayers[i].character;
            ch = *kind;
        }
        if (gOptions.useArchives == 0) {
            sprintf(name, D_00238760, o->scenario, o->scenario, v, ch SPEECH_LANGUAGE);
        } else {
            sprintf(name, D_00238790, o->scenario, v, ch SPEECH_LANGUAGE);
        }
        n = gfx_decode_image_dispatch(path, (u8 *)buf, 0x10001, 0);
        if (n <= 0 || n > SPK_FILE_SIZE) {
            gTalkWork.slotOfCharacter[*kind] = 0xFF;
        } else {
            bind_actor_or_common_spk_subtables((u8 *)buf, 0, i);
        }
    }
    buf = (SPEECH_PTR)gOptions.speech + SPK_FILES;
    if (gOptions.useArchives == 0) {
        sprintf(name, D_002387B0, o->scenario, o->scenario, v SPEECH_LANGUAGE);
    } else {
        sprintf(name, D_002387E0, o->scenario, v SPEECH_LANGUAGE);
    }
    n = gfx_decode_image_dispatch(path, SHARED_FILE(buf, SPK_FILE_SIZE), 0x10001, 0);
    if (n > 0 && n < 0xC000) {
        bind_actor_or_common_spk_subtables(SHARED_FILE(buf, SPK_FILE_SIZE), 0, 4);
    }
    for (spm = (u32)gOptions.speech + SPM_FILES, j = 0; j < (s32)gCharacterCount; j++, spm += SPM_FILE_SIZE) {
        if ((model = gPlayers[j].npcModel) != 0) {
            if (model == 0x5B) {
                kind2 = &gPlayers[j].character;
                ch = *kind2;
            } else {
                kind2 = &gPlayers[j].character;
                ch = *kind2 + 9;
            }
        } else {
            kind2 = &gPlayers[j].character;
            ch = *kind2;
        }
        if (gOptions.useArchives == 0) {
            sprintf(name, D_00238800, o->scenario, o->scenario, v, ch SPEECH_LANGUAGE);
        } else {
            sprintf(name, D_00238830, o->scenario, v, ch SPEECH_LANGUAGE);
        }
        n = gfx_decode_image_dispatch(path, (u8 *)spm, 0x10001, 0);
        if (n <= 0 || n > SPM_FILE_SIZE) {
            gTalkWork.slotOfCharacter[*kind2] = 0xFF;
        } else {
            bind_actor_or_common_spk_subtables((u8 *)spm, 1, j);
        }
    }
    buf = (SPEECH_PTR)gOptions.speech + SPM_FILES;
    if (gOptions.useArchives == 0) {
        sprintf(name, D_00238850, o->scenario, o->scenario, v SPEECH_LANGUAGE);
    } else {
        sprintf(name, D_00238880, o->scenario, v SPEECH_LANGUAGE);
    }
    n = gfx_decode_image_dispatch(path, SHARED_FILE(buf, SPM_FILE_SIZE), 0x10001, 0);
    if (n > 0 && n < 0x8000) {
        bind_actor_or_common_spk_subtables(SHARED_FILE(buf, SPM_FILE_SIZE), 1, 4);
    }
    gWorldState.speechPlayed = v;
}
#endif

// src: PAL-SERVER GUESS (the name)
/* Loads the two sound banks (sets of sounds) the network screens use: "s02_com" into slot 1 and "lobby" into slot 12.
   The online front end and the lobby screens run it as they start.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese. */
void load_named_assets_pair(void) {
    read_snd_file_and_install_bank(D_00238D40, 1);
    read_snd_file_and_install_bank(D_00238D48, 0xC);
}

/* Loads the chosen lobby's sound bank ("s<number>_lobby"; the number comes from the scenario list, func_34B0C0) into
   sound bank place 12, then sets the echo (reverb) to depth 0x2500, the same depth the shop, results and download
   screens use. select_lobby_song runs it when the lobby's music is chosen.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void load_lobby_sound_bank(void) {
    char name[128];

    sprintf(name, D_00238D50, func_34B0C0());
    read_snd_file_and_install_bank(name, 0xC);
    flSndSetRev(1, 4, 0x2500, 0, 0);
}

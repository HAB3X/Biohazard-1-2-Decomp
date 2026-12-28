/* BOTH GAMES | engine > starting up > bootinit.c */
/* Loading and freeing the game's pictures (textures: the images painted onto models and menus). Every loaded texture
   sits in the texture cache (gTextureCache), 256 slots, each holding the texture's handle, its id number, its size and
   how many users hold it. Ids come in ranges, one per kind of picture (build_texture_file_name lists them: players,
   enemies, rooms, effects, cut scenes and more). This file also resets the drawing settings at boot and, in File 1,
   runs the DNAS check's patch loading (DNAS: Sony's online disc check, in NETDNAS.BIN).
   Games: Both games.
   Versions: Japanese. */
#include "common.h"
#include "capcom/render_state.h"
#include "sce.h"
#include "options.h"
#include "task.h"
#include "tim2.h"
#include "actor_step.h"
#include "collection_f2.h"
#include "gamedecl.h"
#include "engine_files_and_disc_decls.h"
#include "engine_sound_decls.h"
#include "engine_starting_up_decls.h"
#include "shared_decls.h"
#include "capcom/draw_helpers.h"
#include "capcom/packet_tim2.h"
#include "engine_starting_up_types.h"
#include "afs_files_decls.h"

/* Used by the US and PAL code below only. */
void PatchInit(void);

void load_texture_list_file(u32 arg, s32 id);
char *build_texture_file_name(s32 id, u32 arg, s32 kind, s32 alt);

typedef struct TexSlot TexSlot;

extern void *gLabelFile[];
extern void *gMessageTable[];

/* Background colour presets (r, g, b). */
u8 gBackgroundColourPresets[16][3] = {
    { 0, 0, 0 },
    { 192, 0, 0 },
    { 0, 192, 0 },
    { 0, 0, 192 },
    { 192, 192, 0 },
    { 0, 192, 192 },
    { 192, 0, 192 },
    { 192, 192, 192 },
    { 64, 0, 0 },
    { 0, 64, 0 },
    { 0, 0, 64 },
    { 0, 64, 32 },
    { 64, 64, 64 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
};

extern TexSlot gTextureCache[0x100];
#if defined(VERSION_F1_PAL)
#define SHARED_TEXTURES 2
#define DEMO_WORK (void *)buf
#define DEMO_FIRST_TEXTURE 0x121840
#define UI_TEXTURES 4
#elif defined(VERSION_F1_US)
#define SHARED_TEXTURES 3
#define DEMO_WORK gOptionsWorkMemory[0]
#define DEMO_FIRST_TEXTURE 0x1E2740
#define UI_TEXTURES 5
#else
#define SHARED_TEXTURES 3
#define DEMO_WORK gOptionsWorkMemory[0]
#define DEMO_FIRST_TEXTURE 0x1E2740
#define UI_TEXTURES 3
#endif
#ifdef VERSION_F2
#else
/* File 1 only. */
s32 D_00218E60[3] = { 0x0, 0x40440, 0xe1340 };
/* File 1 only. */
s32 D_00218E70[3] = { 1, 2, 3 };
#endif

/* The DNAS check (in NETDNAS.BIN), run a step per frame during the logos: 1 nothing to check,
   2 passed, -1 failed, 0 still running. */

extern DnasData gUpdatePatchInfo;
extern u8 gUpdatePatch[0x8000];
extern u8 gUpdatePatchWork[0x8000];
#ifdef VERSION_F2
#else
/* File 1 only. */
s32 D_00218E80[6] = { 0x80940, 0xa0e40, 0x121840, 0x161d40, 0x1a2240, 0x1eac40 };
/* File 1 only. */
s32 D_00218EA0[6] = { 1, 2, 3, 4, 5, 6 };
#endif
extern u32 D_00306650[];    /* (Options) the event list */
s32 Movie_CreateTexture(s32 a);
extern u8 *gTextureLoadBuffer;      /* the load buffer */
extern u8 *gTextureListBuffer;

/* Texture file names, by texture id range (see build_texture_file_name); kind 0 is a texture (DATA\ROM\TEX\
   ... .TEX), 1 a model (DATA\ROM\MODEL\...). */

char D_00237F50[] = "%s%s%02d";
char D_00237F60[] = "%s%s%03d";
char D_00237F78[] = "%s%s%02d_%02d";
char D_00237F88[] = "%s%s%03d_%02d";
char D_00237FA0[] = "%sST\\R%03d\\R%03d%02d%02d";
char D_00237FC0[] = "%sST\\R%03d\\E%03d%02d%02d";
#ifdef VERSION_F2
#else
/* File 1 only. */
char *D_002187F0[144] = {
    "DATA\\ROM\\TEX\\EM\\E00\\E00_00.TEX", "DATA\\ROM\\TEX\\EM\\E00\\E00_01.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_00.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_01.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_03.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_04.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_07.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_08.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_09.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_10.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_11.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_12.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_13.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_14.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_15.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_16.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_17.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_18.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_19.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_20.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_21.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_22.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_23.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_24.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_25.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_26.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_27.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_28.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_29.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_30.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_31.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_32.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_33.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_34.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_35.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_36.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_37.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_38.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_39.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_40.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_41.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_42.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_43.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_44.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_45.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_46.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_47.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_48.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_49.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_50.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_51.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_52.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_53.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_54.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_55.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_56.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_57.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_58.TEX",
    "DATA\\ROM\\TEX\\EM\\E01\\E01_59.TEX", "DATA\\ROM\\TEX\\EM\\E01\\E01_60.TEX",
    "DATA\\ROM\\TEX\\NPC\\LOW\\N200.TEX", "DATA\\ROM\\TEX\\NPC\\LOW\\N201.TEX",
    "DATA\\ROM\\TEX\\NPC\\LOW\\N202.TEX", "DATA\\ROM\\TEX\\NPC\\LOW\\N203.TEX",
    "DATA\\ROM\\TEX\\NPC\\LOW\\N204.TEX", "DATA\\ROM\\TEX\\NPC\\LOW\\N205.TEX",
    "DATA\\ROM\\TEX\\NPC\\LOW\\N206.TEX", "DATA\\ROM\\TEX\\NPC\\LOW\\N207.TEX",
    "DATA\\ROM\\TEX\\NPC\\LOW\\N29.TEX", "DATA\\ROM\\TEX\\NPC\\LOW\\N16.TEX",
    "DATA\\ROM\\TEX\\NPC\\LOW\\N35.TEX", "DATA\\ROM\\TEX\\EM\\E02\\E02_00.TEX",
    "DATA\\ROM\\TEX\\EM\\E02\\E02_01.TEX", "DATA\\ROM\\TEX\\EM\\E02\\E02_02.TEX",
    "DATA\\ROM\\TEX\\EM\\E02\\E02_03.TEX", "DATA\\ROM\\TEX\\EM\\E02\\E02_04.TEX",
    "DATA\\ROM\\TEX\\EM\\E03\\E03_00.TEX", "DATA\\ROM\\TEX\\EM\\E04\\E04_00.TEX",
    "DATA\\ROM\\TEX\\EM\\E05\\E05_00.TEX", "DATA\\ROM\\TEX\\EM\\E06\\E06_00.TEX",
    "DATA\\ROM\\TEX\\EM\\E07\\E07_00.TEX", "DATA\\ROM\\TEX\\EM\\E08\\E08_00.TEX",
    "DATA\\ROM\\TEX\\EM\\E09\\E09_00.TEX", "DATA\\ROM\\TEX\\EM\\E10\\E10_00.TEX",
    "DATA\\ROM\\TEX\\EM\\E11\\E11_00.TEX", "DATA\\ROM\\TEX\\EM\\E12\\E12_00.TEX",
    "DATA\\ROM\\TEX\\EM\\E13\\E13_00.TEX", "DATA\\ROM\\TEX\\EM\\E14\\E14_00.TEX",
    "DATA\\ROM\\TEX\\EM\\E16\\E16_00.TEX", "DATA\\ROM\\TEX\\EM\\E16\\E16_01.TEX",
    "DATA\\ROM\\TEX\\EM\\E17\\E17_00.TEX", "DATA\\ROM\\TEX\\EM\\E17\\E17_10.TEX",
    "DATA\\ROM\\TEX\\EM\\E18\\E18_00.TEX", "DATA\\ROM\\TEX\\EM\\E19\\E19_00.TEX",
    "DATA\\ROM\\TEX\\EM\\E20\\E20_00.TEX", "DATA\\ROM\\TEX\\EM\\E21\\E21_00.TEX",
    "DATA\\ROM\\TEX\\EM\\E22\\E22_00.TEX", "DATA\\ROM\\TEX\\EM\\E22\\E22_01.TEX",
    "DATA\\ROM\\TEX\\EM\\E23\\E23_00.TEX", "DATA\\ROM\\TEX\\EM\\E25\\E25_00.TEX",
    "DATA\\ROM\\TEX\\EM\\E26\\E26_00.TEX", "DATA\\ROM\\TEX\\EM\\E27\\E27_00.TEX",
    "DATA\\ROM\\TEX\\EM\\E27\\E27_01.TEX", "DATA\\ROM\\TEX\\EM\\E27\\E27_02.TEX",
    "DATA\\ROM\\TEX\\EM\\E27\\E27_03.TEX", "DATA\\ROM\\TEX\\EM\\E27\\E27_04.TEX",
    "DATA\\ROM\\TEX\\EM\\E27\\E27_05.TEX", "DATA\\ROM\\TEX\\EM\\E27\\E27_06.TEX",
    "DATA\\ROM\\TEX\\EM\\E27\\E27_07.TEX", "DATA\\ROM\\TEX\\EM\\E27\\E27_08.TEX",
    "DATA\\ROM\\TEX\\EM\\E27\\E27_09.TEX", "DATA\\ROM\\TEX\\EM\\E28\\E28_00.TEX",
    "DATA\\ROM\\TEX\\EM\\E29\\E29_00.TEX", "DATA\\ROM\\TEX\\EM\\E29\\E29_01.TEX",
    "DATA\\ROM\\TEX\\EM\\E31\\E31_00.TEX", "DATA\\ROM\\TEX\\EM\\E32\\E32_00.TEX",
    "DATA\\ROM\\TEX\\EM\\E33\\E33_00.TEX", "DATA\\ROM\\TEX\\EM\\E33\\E33_01.TEX",
    "DATA\\ROM\\TEX\\EM\\E34\\E34_00.TEX", "DATA\\ROM\\TEX\\EM\\E35\\E35_00.TEX",
    "DATA\\ROM\\TEX\\EM\\E36\\E36_00.TEX", "DATA\\ROM\\TEX\\EM\\E36\\E36_01.TEX",
    "DATA\\ROM\\TEX\\EM\\E38\\E38_00.TEX", "DATA\\ROM\\TEX\\EM\\E39\\E39_00.TEX",
    "DATA\\ROM\\TEX\\EM\\E40\\E40_00.TEX", "DATA\\ROM\\TEX\\EM\\E41\\E41_00.TEX",
    "DATA\\ROM\\TEX\\EM\\E42\\E42_00.TEX", "DATA\\ROM\\TEX\\EM\\E43\\E43_00.TEX",
    "DATA\\ROM\\TEX\\EM\\E43\\E43_01.TEX", "DATA\\ROM\\TEX\\EM\\E45\\E45_00.TEX",
    "DATA\\ROM\\TEX\\EM\\E46\\E46_00.TEX", "DATA\\ROM\\TEX\\EM\\E47\\E47_00.TEX",
    "DATA\\ROM\\TEX\\EM\\E48\\E48_00.TEX", "DATA\\ROM\\TEX\\EM\\E49\\E49_00.TEX",
    "DATA\\ROM\\TEX\\EM\\E50\\E50_00.TEX", "DATA\\ROM\\TEX\\EM\\E53\\E53_00.TEX",
    "DATA\\ROM\\TEX\\EM\\E54\\E54_00.TEX", "DATA\\ROM\\TEX\\EM\\E55\\E55_00.TEX",
    "DATA\\ROM\\TEX\\EM\\E56\\E56_00.TEX", "DATA\\ROM\\TEX\\EM\\E58\\E58_00.TEX",
    "DATA\\ROM\\TEX\\EM\\E58\\E58_01.TEX", "DATA\\ROM\\TEX\\EM\\E59\\E59_00.TEX",
    "DATA\\ROM\\TEX\\EM\\E61\\E61_00.TEX", "DATA\\ROM\\TEX\\EM\\E61\\E61_01.TEX",
};

/* File 1 only. */
char *D_00218A30[32] = {
    "DATA\\ROM\\TEX\\EM\\HE00\\HE00_00.TEX", "DATA\\ROM\\TEX\\EM\\HE00\\HE00_01.TEX",
    "DATA\\ROM\\TEX\\EM\\HE01\\HE01_00.TEX", "DATA\\ROM\\TEX\\EM\\HE01\\HE01_01.TEX",
    "DATA\\ROM\\TEX\\EM\\HE01\\HE01_03.TEX", "DATA\\ROM\\TEX\\EM\\HE01\\HE01_04.TEX",
    "DATA\\ROM\\TEX\\EM\\HE01\\HE01_06.TEX", "DATA\\ROM\\TEX\\EM\\HE01\\HE01_07.TEX",
    "DATA\\ROM\\TEX\\EM\\HE01\\HE01_08.TEX", "DATA\\ROM\\TEX\\EM\\HE01\\HE01_09.TEX",
    "DATA\\ROM\\TEX\\EM\\HE01\\HE01_10.TEX", "DATA\\ROM\\TEX\\EM\\HE01\\HE01_11.TEX",
    "DATA\\ROM\\TEX\\EM\\HE01\\HE01_12.TEX", "DATA\\ROM\\TEX\\EM\\HE01\\HE01_13.TEX",
    "DATA\\ROM\\TEX\\EM\\HE01\\HE01_15.TEX", "DATA\\ROM\\TEX\\EM\\HE01\\HE01_17.TEX",
    "DATA\\ROM\\TEX\\EM\\HE01\\HE01_56.TEX", "DATA\\ROM\\TEX\\EM\\HE02\\HE02_01.TEX",
    "DATA\\ROM\\TEX\\EM\\HE02\\HE02_02.TEX", "DATA\\ROM\\TEX\\EM\\HE02\\HE02_03.TEX",
    "DATA\\ROM\\TEX\\EM\\HE03\\HE03_00.TEX", "DATA\\ROM\\TEX\\EM\\HE06\\HE06_00.TEX",
    "DATA\\ROM\\TEX\\EM\\HE07\\HE07_00.TEX", "DATA\\ROM\\TEX\\EM\\HE09\\HE09_00.TEX",
    "DATA\\ROM\\TEX\\EM\\HE18\\HE18_00.TEX", "DATA\\ROM\\TEX\\EM\\HE22\\HE22_00.TEX",
    "DATA\\ROM\\TEX\\EM\\HE23\\HE23_00.TEX", "DATA\\ROM\\TEX\\EM\\HE29\\HE29_00.TEX",
    "DATA\\ROM\\TEX\\EM\\HE36\\HE36_00.TEX", "DATA\\ROM\\TEX\\EM\\HE43\\HE43_01.TEX", 0, 0,
};

/* File 1 only. */
char *D_00218AB0[156] = {
    "DATA\\ROM\\MODEL\\EM\\E00_00", "DATA\\ROM\\MODEL\\EM\\E00_01",
    "DATA\\ROM\\MODEL\\EM\\E01_00", "DATA\\ROM\\MODEL\\EM\\E01_01",
    "DATA\\ROM\\MODEL\\EM\\E01_03", "DATA\\ROM\\MODEL\\EM\\E01_04",
    "DATA\\ROM\\MODEL\\EM\\E01_07", "DATA\\ROM\\MODEL\\EM\\E01_08",
    "DATA\\ROM\\MODEL\\EM\\E01_09", "DATA\\ROM\\MODEL\\EM\\E01_10",
    "DATA\\ROM\\MODEL\\EM\\E01_11", "DATA\\ROM\\MODEL\\EM\\E01_12",
    "DATA\\ROM\\MODEL\\EM\\E01_13", "DATA\\ROM\\MODEL\\EM\\E01_14",
    "DATA\\ROM\\MODEL\\EM\\E01_15", "DATA\\ROM\\MODEL\\EM\\E01_16",
    "DATA\\ROM\\MODEL\\EM\\E01_17", "DATA\\ROM\\MODEL\\EM\\E01_18",
    "DATA\\ROM\\MODEL\\EM\\E01_19", "DATA\\ROM\\MODEL\\EM\\E01_20",
    "DATA\\ROM\\MODEL\\EM\\E01_21", "DATA\\ROM\\MODEL\\EM\\E01_22",
    "DATA\\ROM\\MODEL\\EM\\E01_23", "DATA\\ROM\\MODEL\\EM\\E01_24",
    "DATA\\ROM\\MODEL\\EM\\E01_25", "DATA\\ROM\\MODEL\\EM\\E01_26",
    "DATA\\ROM\\MODEL\\EM\\E01_27", "DATA\\ROM\\MODEL\\EM\\E01_28",
    "DATA\\ROM\\MODEL\\EM\\E01_29", "DATA\\ROM\\MODEL\\EM\\E01_30",
    "DATA\\ROM\\MODEL\\EM\\E01_31", "DATA\\ROM\\MODEL\\EM\\E01_32",
    "DATA\\ROM\\MODEL\\EM\\E01_33", "DATA\\ROM\\MODEL\\EM\\E01_34",
    "DATA\\ROM\\MODEL\\EM\\E01_35", "DATA\\ROM\\MODEL\\EM\\E01_36",
    "DATA\\ROM\\MODEL\\EM\\E01_37", "DATA\\ROM\\MODEL\\EM\\E01_38",
    "DATA\\ROM\\MODEL\\EM\\E01_39", "DATA\\ROM\\MODEL\\EM\\E01_40",
    "DATA\\ROM\\MODEL\\EM\\E01_41", "DATA\\ROM\\MODEL\\EM\\E01_42",
    "DATA\\ROM\\MODEL\\EM\\E01_43", "DATA\\ROM\\MODEL\\EM\\E01_44",
    "DATA\\ROM\\MODEL\\EM\\E01_45", "DATA\\ROM\\MODEL\\EM\\E01_46",
    "DATA\\ROM\\MODEL\\EM\\E01_47", "DATA\\ROM\\MODEL\\EM\\E01_48",
    "DATA\\ROM\\MODEL\\EM\\E01_49", "DATA\\ROM\\MODEL\\EM\\E01_50",
    "DATA\\ROM\\MODEL\\EM\\E01_51", "DATA\\ROM\\MODEL\\EM\\E01_52",
    "DATA\\ROM\\MODEL\\EM\\E01_53", "DATA\\ROM\\MODEL\\EM\\E01_54",
    "DATA\\ROM\\MODEL\\EM\\E01_55", "DATA\\ROM\\MODEL\\EM\\E01_56",
    "DATA\\ROM\\MODEL\\EM\\E01_57", "DATA\\ROM\\MODEL\\EM\\E01_58",
    "DATA\\ROM\\MODEL\\EM\\E01_59", "DATA\\ROM\\MODEL\\EM\\E01_60",
    "DATA\\ROM\\MODEL\\NPC\\N200", "DATA\\ROM\\MODEL\\NPC\\N201",
    "DATA\\ROM\\MODEL\\NPC\\N202", "DATA\\ROM\\MODEL\\NPC\\N203",
    "DATA\\ROM\\MODEL\\NPC\\N204", "DATA\\ROM\\MODEL\\NPC\\N205",
    "DATA\\ROM\\MODEL\\NPC\\N206", "DATA\\ROM\\MODEL\\NPC\\N207",
    "DATA\\ROM\\MODEL\\NPC\\N29", "DATA\\ROM\\MODEL\\NPC\\N16",
    "DATA\\ROM\\MODEL\\NPC\\N35", "DATA\\ROM\\MODEL\\EM\\E02_00",
    "DATA\\ROM\\MODEL\\EM\\E02_01", "DATA\\ROM\\MODEL\\EM\\E02_02",
    "DATA\\ROM\\MODEL\\EM\\E02_03", "DATA\\ROM\\MODEL\\EM\\E02_04",
    "DATA\\ROM\\MODEL\\EM\\E03_00", "DATA\\ROM\\MODEL\\EM\\E03_01",
    "DATA\\ROM\\MODEL\\EM\\E04_00", "DATA\\ROM\\MODEL\\EM\\E05_00",
    "DATA\\ROM\\MODEL\\EM\\E06_00", "DATA\\ROM\\MODEL\\EM\\E07_00",
    "DATA\\ROM\\MODEL\\EM\\E08_00", "DATA\\ROM\\MODEL\\EM\\E09_00",
    "DATA\\ROM\\MODEL\\EM\\E10_00", "DATA\\ROM\\MODEL\\EM\\E11_00",
    "DATA\\ROM\\MODEL\\EM\\E12_00", "DATA\\ROM\\MODEL\\EM\\E13_00",
    "DATA\\ROM\\MODEL\\EM\\E14_00", "DATA\\ROM\\MODEL\\EM\\E16_00",
    "DATA\\ROM\\MODEL\\EM\\E16_01", "DATA\\ROM\\MODEL\\EM\\E17_00",
    "DATA\\ROM\\MODEL\\EM\\E17_01", "DATA\\ROM\\MODEL\\EM\\E17_10",
    "DATA\\ROM\\MODEL\\EM\\E18_00", "DATA\\ROM\\MODEL\\EM\\E19_00",
    "DATA\\ROM\\MODEL\\EM\\E20_00", "DATA\\ROM\\MODEL\\EM\\E21_00",
    "DATA\\ROM\\MODEL\\EM\\E22_00", "DATA\\ROM\\MODEL\\EM\\E22_01",
    "DATA\\ROM\\MODEL\\EM\\E23_00", "DATA\\ROM\\MODEL\\EM\\E24_00",
    "DATA\\ROM\\MODEL\\EM\\E25_00", "DATA\\ROM\\MODEL\\EM\\E26_00",
    "DATA\\ROM\\MODEL\\EM\\E27_00", "DATA\\ROM\\MODEL\\EM\\E27_01",
    "DATA\\ROM\\MODEL\\EM\\E27_02", "DATA\\ROM\\MODEL\\EM\\E27_03",
    "DATA\\ROM\\MODEL\\EM\\E27_04", "DATA\\ROM\\MODEL\\EM\\E27_05",
    "DATA\\ROM\\MODEL\\EM\\E27_06", "DATA\\ROM\\MODEL\\EM\\E27_07",
    "DATA\\ROM\\MODEL\\EM\\E27_08", "DATA\\ROM\\MODEL\\EM\\E27_09",
    "DATA\\ROM\\MODEL\\EM\\E28_00", "DATA\\ROM\\MODEL\\EM\\E29_00",
    "DATA\\ROM\\MODEL\\EM\\E29_01", "DATA\\ROM\\MODEL\\EM\\E29_02",
    "DATA\\ROM\\MODEL\\EM\\E31_00", "DATA\\ROM\\MODEL\\EM\\E32_00",
    "DATA\\ROM\\MODEL\\EM\\E33_00", "DATA\\ROM\\MODEL\\EM\\E33_01",
    "DATA\\ROM\\MODEL\\EM\\E34_00", "DATA\\ROM\\MODEL\\EM\\E35_00",
    "DATA\\ROM\\MODEL\\EM\\E36_00", "DATA\\ROM\\MODEL\\EM\\E36_01",
    "DATA\\ROM\\MODEL\\EM\\E37_00", "DATA\\ROM\\MODEL\\EM\\E37_01",
    "DATA\\ROM\\MODEL\\EM\\E38_00", "DATA\\ROM\\MODEL\\EM\\E39_00",
    "DATA\\ROM\\MODEL\\EM\\E40_00", "DATA\\ROM\\MODEL\\EM\\E41_00",
    "DATA\\ROM\\MODEL\\EM\\E42_00", "DATA\\ROM\\MODEL\\EM\\E43_00",
    "DATA\\ROM\\MODEL\\EM\\E43_01", "DATA\\ROM\\MODEL\\EM\\E45_00",
    "DATA\\ROM\\MODEL\\EM\\E46_00", "DATA\\ROM\\MODEL\\EM\\E46_01",
    "DATA\\ROM\\MODEL\\EM\\E46_02", "DATA\\ROM\\MODEL\\EM\\E47_00",
    "DATA\\ROM\\MODEL\\EM\\E47_01", "DATA\\ROM\\MODEL\\EM\\E48_00",
    "DATA\\ROM\\MODEL\\EM\\E49_00", "DATA\\ROM\\MODEL\\EM\\E50_00",
    "DATA\\ROM\\MODEL\\EM\\E53_00", "DATA\\ROM\\MODEL\\EM\\E54_00",
    "DATA\\ROM\\MODEL\\EM\\E55_00", "DATA\\ROM\\MODEL\\EM\\E56_00",
    "DATA\\ROM\\MODEL\\EM\\E58_00", "DATA\\ROM\\MODEL\\EM\\E58_01",
    "DATA\\ROM\\MODEL\\EM\\E59_00", "DATA\\ROM\\MODEL\\EM\\E61_00",
    "DATA\\ROM\\MODEL\\EM\\E61_01", 0, 0, 0,
};

/* File 1 only. */
char *D_00218D20[32] = {
    "DATA\\ROM\\MODEL\\EM\\HE00_00", "DATA\\ROM\\MODEL\\EM\\HE00_01",
    "DATA\\ROM\\MODEL\\EM\\HE01_00", "DATA\\ROM\\MODEL\\EM\\HE01_01",
    "DATA\\ROM\\MODEL\\EM\\HE01_03", "DATA\\ROM\\MODEL\\EM\\HE01_04",
    "DATA\\ROM\\MODEL\\EM\\HE01_06", "DATA\\ROM\\MODEL\\EM\\HE01_07",
    "DATA\\ROM\\MODEL\\EM\\HE01_08", "DATA\\ROM\\MODEL\\EM\\HE01_09",
    "DATA\\ROM\\MODEL\\EM\\HE01_10", "DATA\\ROM\\MODEL\\EM\\HE01_11",
    "DATA\\ROM\\MODEL\\EM\\HE01_12", "DATA\\ROM\\MODEL\\EM\\HE01_13",
    "DATA\\ROM\\MODEL\\EM\\HE01_15", "DATA\\ROM\\MODEL\\EM\\HE01_17",
    "DATA\\ROM\\MODEL\\EM\\HE01_56", "DATA\\ROM\\MODEL\\EM\\HE02_01",
    "DATA\\ROM\\MODEL\\EM\\HE02_02", "DATA\\ROM\\MODEL\\EM\\HE02_03",
    "DATA\\ROM\\MODEL\\EM\\HE03_00", "DATA\\ROM\\MODEL\\EM\\HE06_00",
    "DATA\\ROM\\MODEL\\EM\\HE07_00", "DATA\\ROM\\MODEL\\EM\\HE09_00",
    "DATA\\ROM\\MODEL\\EM\\HE18_00", "DATA\\ROM\\MODEL\\EM\\HE22_00",
    "DATA\\ROM\\MODEL\\EM\\HE23_00", "DATA\\ROM\\MODEL\\EM\\HE29_00",
    "DATA\\ROM\\MODEL\\EM\\HE36_00", "DATA\\ROM\\MODEL\\EM\\HE43_01", 0, 0,
};
#endif
char D_00238070[] = "MOVIE64.TM2";
char D_00238080[] = "MOVIE128.TM2";

/* Puts the drawing settings back to the game's defaults: fog off (set to run from 500 to 10000 game units away), no
   scissor (cut-off box), fade, scrolling or shine. Runs when the menus start (reset_front_end_graphics) and when a
   game's screen is set up. keep 1 skips the long list and only resets the last few settings.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void init_cached_render_mode(s32 keep) {
    f32 fogNear;
    f32 fogFar;
    s32 n = 10000;

    fogNear = 500.0f;
    fogFar = n;
    /* An empty function in the release (see gamestart.c). */
    Loading_Request();
    /* The full reset: each line puts one drawing setting back to off or its default. The numbers are the render
       code's own values (what lighting 0x200 and material state 2 select is not known yet). */
    if (keep == 0) {
        flSetRenderState(RS_COLOR, 0);
        flSetRenderState(RS_LIGHTING, 0x200);
        flSetRenderState(RS_MATERIAL_STATE, 2);
        flSetRenderState(RS_FOG_ON, 0);
        flSetRenderState(RS_FOG_COLOR, 0x80FFFFFF);
        flSetRenderState(RS_FOG_NEAR, *(u32 *)&fogNear);
        flSetRenderState(RS_FOG_FAR, *(u32 *)&fogFar);
        flSetRenderState(RS_SCISSOR, 0);
        flSetRenderState(RS_FADE_ON, 0);
        flSetRenderState(RS_UV_SCROLL, 0);
        flSetRenderState(RS_SPECULAR, 0);
        flSetRenderState(RS_CULL, 0);
    }
    /* Four drawing bytes kept in the options block (their use is not known yet). */
    D_003065D2[0] = 0;
    D_003065D0[0] = 4;
    D_003065D1[0] = 5;
    D_003065D3[0] = 0xFF;
    /* Normal see-through blending and smooth texture filtering, always reset. */
    flSetRenderState(RS_BLEND, 0x32);
    flSetRenderState(RS_TEX_FILTER, 0x10000);
}

/* Paints the screen's empty background with preset colour i (0 black, 1 red, 2 green, 3 blue and so on, from
   gBackgroundColourPresets) and keeps the colour in gBackgroundColour. Runs when the menus start, when a room's
   effects load and when character select or a COLLECTION preview opens.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void set_background_colour(s32 i) {
    u8 *c = gBackgroundColourPresets[i];

    gBackgroundColour[0] = c[0];
    gBackgroundColour[1] = c[1];
    gBackgroundColour[2] = c[2];
    flSetRenderState(RS_BG_COLOR,
                     (gBackgroundColour[0] << 16) | 0xFF000000 | (gBackgroundColour[1] << 8) | gBackgroundColour[2]);
}

// src: PAL-SERVER 0x001A79B0 GUESS (confidence: high)
/* Unpacks a packed (LZ compressed) picture file. The packed data is a list of 2-byte numbers ("words"). One control
   word comes before each group of 16 items; each of its 16 bits, from the highest, says what the next item is: a
   plain word to copy, or a "copy again" code (a count and a distance back into what is already unpacked). Distance 0
   writes zeros instead, and count 0 with distance 0 ends the data. src is the packed data; dst receives the result.
   Runs when the menus' picture files and some model files load.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese. */
void lz_decompress_halfwords(u16 *src, u16 *dst) {
    s32 flags = 0;
    s32 bit = 0;
    u32 n;
    u32 off;
    u16 *from;

    for (;;) {
        /* Every 16 items: read the next control word. */
        if (bit == 0) {
            flags = *(s16 *)src++;
            bit = 0x8000;
        }
        /* A "copy again" code: the word's top 5 bits are the count (0 to 31), its low 11 bits the distance back (up
           to 2,047 words); count 0 puts the count in the next word. */
        if (flags & bit) {
            off = *src++;
            n = off >> 11;
            if (n != 0) {
                off &= 0x7FF;
            } else {
                n = *src++;
            }
            /* Distance 0: write zeros. Count 0 as well ends the data. */
            if (off == 0) {
                if (n == 0) {
                    return;
                }
                do {
                    *dst++ = 0;
                    n--;
                } while (n != 0);
            } else {
                /* Copy count words from the place distance words back. */
                from = dst - off;
                do {
                    n--;
                    *dst++ = *from++;
                } while (n != 0);
            }
        } else {
            /* A plain word: copy it. */
            *dst++ = *src++;
        }
        /* Move on to the control word's next bit. */
        bit >>= 1;
    }
}

/* Turns a room texture id into its place in the cache. Room textures load into one of two banks in turn
   (gRoomAssetBank, 0 or 1, swapped as each room loads). Ids 0x2100 to 0x23FF (8448 to 9215) count 48 (0x30) a bank;
   in the cache they sit at 0x1800 (6144) plus 128 (0x80) a bank. Other ids come back as they are. Runs inside every
   lookup by id below.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
static s32 normalize_asset_key_range(s32 id) {
    if (id >= 0x2100 && id < 0x2400) {
        id -= gRoomAssetBank * 0x30 + 0x2100;
        id += (gRoomAssetBank << 7) + 0x1800;
    }
    return id;
}

// src: PAL-SERVER 0x001CBCB0 GUESS (confidence: high)
/* Finds the loaded texture with this id (a room texture's id first turned into its cache place,
   normalize_asset_key_range) and returns its handle (the number the drawing code uses for it); 0 when it is not
   loaded. Runs whenever a menu, notice or file loader looks a picture up.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese. */
s32 rescache_lookup_current(s32 id) {
    TexSlot *t;
    s32 i;

    id = normalize_asset_key_range(id);
    t = gTextureCache;
    for (i = 0; i < 256; i++, t++) {
        if (t->tex != 0 && t->id == id) {
            return t->tex;
        }
    }
    return 0;
}

/* Finds the loaded texture n places after the current base id (set_current_asset_registry_key) and returns its handle;
   0 when it is not loaded. Runs as a model's materials load (load_model_materials).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 find_asset_handle_at_offset(s32 n) {
    TexSlot *t;
    s32 i;
    s32 id;

    id = n + normalize_asset_key_range(gAssetKeyBase);
    t = gTextureCache;
    for (i = 0; i < 256; i++, t++) {
        if (t->tex != 0 && t->id == id) {
            return t->tex;
        }
    }
    return 0;
}

// src: PAL-SERVER 0x001CBD20 GUESS (confidence: high)
/* Finds the texture of entry n (0 to 5) of a model's list of texture ids and returns its handle; 0 when the entry is
   past 5, is -1 (no texture) or is not loaded. Runs as a model's materials load (load_model_materials).
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese. */
s32 rescache_lookup_by_index_array(s16 *tex, s32 n) {
    TexSlot *t;
    s32 i;
    s32 id;

    if (n > 5) {
        return 0;
    }
    id = tex[n];
    if (id == -1) {
        return 0;
    }
    t = gTextureCache;
    for (i = 0; i < 256; i++, t++) {
        if (t->tex != 0 && t->id == id) {
            return t->tex;
        }
    }
    return 0;
}

// src: PAL-SERVER 0x001CB4E0 GUESS (confidence: high)
/* Returns the first empty slot of the 256-slot texture cache, or 0 (none) when the cache is full. Runs before each
   picture is added to the cache.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese. */
static TexSlot *rescache_find_free_slot(void) {
    TexSlot *t = gTextureCache;
    s32 i;

    for (i = 0; i < 256; i++, t++) {
        if (t->tex == 0) {
            return t;
        }
    }
    return NULL;
}

// src: PAL-SERVER 0x001CB490 GUESS (confidence: high)
/* Frees a texture handle. The handle carries two numbers: the low half is the picture, the high half its palette (the
   picture's colour list). Each one that is not 0 is freed. Runs whenever a cached picture is let go.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese. */
void resource_release_low_high_handles(s32 handle) {
    s32 tex = handle & 0xFFFF;
    u32 pal;

    if (tex != 0) {
        flReleaseTextureHandle(tex);
    }
    pal = (u32)(handle & 0xFFFF0000) >> 16;
    if (pal != 0) {
        flReleasePaletteHandle(pal);
    }
}

// src: PAL-SERVER 0x001CB530 GUESS (confidence: high)
/* Lets go of a cached texture once. When no user holds it any more, the texture is freed and its slot emptied. Runs
   when a screen or room lets its pictures go, and when a picture could not be made.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese. */
void rescache_decref_and_free(TexSlot *t) {
    if (t->tex != 0) {
        t->refs--;
        if (t->refs <= 0) {
            resource_release_low_high_handles(t->tex);
            memset(t, 0, sizeof(TexSlot));
        }
    }
}

#ifndef VERSION_F2
/* The base number for the pictures loaded next; -1 while none is set.
   Games: File 1 only.
   Versions: Japanese. */
s32 gAssetKeyBase = -1;
#endif

/* Frees every cached texture but slot 0 (the demo screens' shared picture) and clears the base id. Run when a game or
   menu ends and its pictures are no longer needed.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void TexCache_FreeAll(void) {
    TexSlot *t = gTextureCache;
    s32 i;

    for (i = 1, t++; i < 256; i++, t++) {
        if (t->tex != 0) {
            resource_release_low_high_handles(t->tex);
        }
        memset(t, 0, 0x10);
    }
    gAssetKeyBase = -1;
}

// src: PAL-SERVER 0x001CB590 GUESS (confidence: high)
/* Finds the loaded texture with this id and counts one more user of it; 0 (none) when it is not loaded. Runs before
   a picture file is loaded, so a picture already in the cache is shared, not loaded twice.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese. */
static TexSlot *rescache_find_by_id_incref(s32 id) {
    TexSlot *t = gTextureCache;
    s32 i;

    for (i = 0; i < 256; i++, t++) {
        if (t->tex != 0 && t->id == id) {
            t->refs++;
            return t;
        }
    }
    return NULL;
}

// src: PAL-SERVER 0x001CB5F0 GUESS (confidence: high)
/* Makes a texture from a TIM2 picture (Sony's picture file format) already in memory at addr, under this id. It returns
   the cache slot, or 0 (none) when the cache is full or the picture cannot be made. When the picture's size cannot be
   read, the slot keeps the picture with no id and no user count. Runs as the menus' and rooms' picture files load.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese. */
TexSlot *rescache_alloc_load_variantA(s32 id, u32 addr) {
    PixFormat fmt;
    s32 ok;
    TexSlot *t = rescache_find_free_slot();

    if (t == NULL) {
        return NULL;
    }
    t->tex = Tex_CreateFromTim2((void *)addr, 4);
    if ((ok = t->tex) != 0) {
        /* Keep the id, size and colour depth in the slot, with one user. */
        if (flRetrieveTextureInfo(&fmt, ok & 0xFFFF) == 1) {
            t->id = id;
            t->w = fmt.width;
            t->h = fmt.height;
            t->bpp = fmt.bpp;
            t->refs = 1;
        }
        return t;
    }
    /* The picture could not be made: give the slot back. */
    rescache_decref_and_free(t);
    return NULL;
}

/* The same as rescache_alloc_load_variantA for a BMP picture (the Windows picture format) in memory: it answers the
   cache slot, or 0 (none) when the cache is full or the picture cannot be made. The online web pages use it.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese. */
TexSlot *rescache_alloc_load_variantB(s32 id, u32 addr) {
    PixFormat fmt;
    s32 ok;
    TexSlot *t = rescache_find_free_slot();

    if (t == NULL) {
        return NULL;
    }
    t->tex = flCreateTextureFromBMP_mem((void *)addr, 4);
    if ((ok = t->tex) != 0) {
        if (flRetrieveTextureInfo(&fmt, ok & 0xFFFF) == 1) {
            t->id = id;
            t->w = fmt.width;
            t->h = fmt.height;
            t->bpp = fmt.bpp;
            t->refs = 1;
        }
        return t;
    }
    rescache_decref_and_free(t);
    return NULL;
}

#ifdef VERSION_F2
/* Loads the menus' shared picture (texture id 0, from the demo screens' picture file) unless it is loaded already. The
   front end runs it when it starts.
   Name: worked out from what it does.

   How the games differ: File 1 reads demo_com.tex and takes the picture at a fixed place in it; File 2's file (also
   data\rom\scene\pit_tex\demo_com.tex, named by D_00247810) holds a list of pictures and it takes the last one.

   Games: File 2 only.
   Versions: Japanese. */
void load_demo_common_texture(void) {
    char name[256];
    u32 out;
    u32 buf;
    u32 *e;
    s32 i;

    /* Only when it is not loaded yet. */
    if (rescache_lookup_current(0) == 0) {
        /* Load the packed file into the shared work memory and unpack it 1 MB further on. */
        buf = (u32)gOptionsWorkMemory[0];
        out = buf + 0x100000;
        strcpy(name, D_00247810);
        if (gfx_decode_image_dispatch(name, (u8 *)buf, 1, 0) != 0) {
            /* The file starts with a count and a list of (place, size) pairs: step to the last pair. */
            e = (u32 *)buf + 2;
            for (i = 0; i < ((s32 *)buf)[1] - 1; i++) {
                e += 2;
            }
            /* Unpack the last picture and make it texture 0. */
            lz_decompress_halfwords((u16 *)(buf + e[0]), (u16 *)out);
            rescache_alloc_load_variantA(0, out);
        }
    }
}
#else
/* Loads the menus' shared picture (texture id 0, from data\rom\scene\pit_tex\demo_com.tex) unless it is loaded already.
   The front end runs it when it starts.
   Name: worked out from what it does.

   How the games differ: File 1 reads demo_com.tex and takes the picture at a fixed place in it; File 2's file (also
   demo_com.tex, named by D_00247810) holds a list of pictures and it takes the last one.

   Games: File 1 only.
   Versions: Japanese. */
void load_demo_common_texture(void) {
    char name[256];
    u32 out;
    u32 buf;

    /* Only when it is not loaded yet. */
    if (rescache_lookup_current(0) == 0) {
        /* Load the packed file into the shared work memory and unpack it 1 MB further on. */
        buf = (u32)gOptionsWorkMemory[0];
        out = buf + 0x100000;
        strcpy(name, "data\\rom\\scene\\pit_tex\\demo_com.tex");
        if (gfx_decode_image_dispatch(name, gOptionsWorkMemory[0], 1, 0) != 0) {
            /* Unpack it; the picture sits 1,976,128 bytes (0x1E2740, about 1.9 MB) into the result. */
            lz_decompress_halfwords((u16 *)buf, (u16 *)out);
            rescache_alloc_load_variantA(0, out + 0x1E2740);
        }
    }
}
#endif

/* Gets the screen ready for the menus: clears the drawing lists, paints the background black, resets the drawing
   settings, starts the letterbox and fade tasks (tasks: jobs the game runs every frame), marks the game as out of play
   (gOptions.inGame = 0), loads the menu sounds and the shared picture, and picks font 6 (the menus' lettering) with an
   empty text area. Runs at start-up and each time a game ends and the menus come back (return_to_front_end).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void reset_front_end_graphics(void) {
    DrawCb_Init();
    DrawCb_Reset();
    set_background_colour(0);
    init_cached_render_mode(0);
    Tsk_Execute(Letterbox_Update, 0xA);
    Tsk_Execute(LevelFade_Update, 0xB);
    gOptions.inGame = 0;
    load_common_sound_bank();
    load_demo_common_texture();
    select_font6_reset_text_workspace();
}

/* Loads the three boot pictures from demo_com.tex as textures 1, 2 and 3 (their ids are in the table D_00218E70; their
   places in the unpacked file, 0, 263,232 and 922,432 bytes, in D_00218E60). The boot task runs it before the logos.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void load_demo_shared_textures(void) {
    char name[256];
    u32 out;
    u32 buf;
    s32 i;

    buf = (u32)gOptionsWorkMemory[0];
    out = buf + 0x100000;
    strcpy(name, "data\\rom\\scene\\pit_tex\\demo_com.tex");
    if (gfx_decode_image_dispatch(name, gOptionsWorkMemory[0], 1, 0) != 0) {
        /* Unpack the file, then make each picture a texture. */
        lz_decompress_halfwords((u16 *)buf, (u16 *)out);
        for (i = 0; i < 3; i++) {
            rescache_alloc_load_variantA(D_00218E70[i], out + D_00218E60[i]);
        }
    }
}

// src: MH1 0x0028CAC0
/* Gets the update patch loading ready to start: sets its step (DR_NO_0), its two decoding counters (DP_r_no, DP_cnt)
   and its answer (DP_end) to 0. Runs once NETDNAS.BIN (the DNAS code) has loaded at start-up.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: File 1 only.
   Versions: Japanese. */
void PatchLoadinDNAS_Init(void) {
    DR_NO_0 = 0;
    DP_r_no = 0;
    DP_cnt = 0;
    DP_end = 0;
}

/* Runs one step of unpacking the update patch: up to 32 KB (0x8000 bytes) of fixes to the game's code, downloaded
   online and kept in the save. The DNAS code decodes it (func_743F50) and it is then applied to the game's code
   (apply_overlay_patch). The boot task calls it once a frame during the logos until it answers. Returns 0 while it is
   still running, 1 when there is no patch, 2 when the patch was decoded and applied, -1 when decoding failed.

   Steps (DR_NO_0): 0 starts (or answers 1 when the patch is empty) and runs on into 1, which moves on to 2; next
   frame 2 runs on into 3, and 3 decodes a piece each frame until it answers.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 UpdatePatch_LoadStep(void) {
    s32 r;
    DnasData *f = &gUpdatePatchInfo;

    /* Already answered: give the same answer again. */
    if (DP_end != 0) {
        return (s8)(s32)DP_end;
    }
    switch (DR_NO_0) {
    case 0:
        /* Step 0: no patch, answer 1. Else copy the patch to the work area and reset the counters. */
        if (f->size == 0) {
            DP_end = 1;
            break;
        }
        DR_NO_0++;
        DP_r_no = 0;
        DP_cnt = 0;
        memcpy(gUpdatePatchWork, gUpdatePatch, 0x8000);
    case 1:
        /* Step 0 runs on into step 1, which only moves on. */
        DR_NO_0++;
        break;
    case 2:
        /* Step 2 moves on and runs on into step 3. */
        DR_NO_0++;
    case 3:
        /* Step 3: decode the next piece. Above 0: done, apply the patch (answer 2). Below 0: failed, reset the DNAS
           library (answer -1). */
        r = func_743F50(&DP_r_no, &DP_cnt, gUpdatePatchWork, f->size, 0x8000);
        if (r > 0) {
            apply_overlay_patch(0);
            DR_NO_0 = 0;
            DP_end = 2;
            DP_r_no = 0;
            DP_cnt = 0;
        } else if (r < 0) {
#ifdef VERSION_F1_US
            PatchInit();
#endif
            PatchInitCS();
            DR_NO_0 = 0;
            DP_end = -1;
            DP_r_no = 0;
            DP_cnt = 0;
        }
        break;
    }
    return DP_end;
}

/* Lets go of the textures with ids first to first + n - 1, once each. Runs when a screen, the title or a message
   lets its pictures go.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void release_assets_by_key_range(s32 first, s32 n) {
    TexSlot *t;
    s32 i, j;
    s32 id;

    for (i = 0; i < n; i++) {
        id = first + i;
        for (j = 0, t = gTextureCache; j < 256; j++, t++) {
            if (t->tex != 0 && t->id == id) {
                rescache_decref_and_free(t);
                break;
            }
        }
    }
}

/* Frees the cached texture with this handle at once, whatever its user count, and empties its slot (slot 0 is never
   touched). The online web pages use it (release_page_textures). The "2" in the name marks it as the second way of
   freeing from the cache (the first, rescache_decref_and_free, goes by user count).
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese. */
void rescache2_release_by_handle(s32 handle) {
    TexSlot *t = gTextureCache;
    s32 i;

    for (i = 1, t++; i < 256; i++, t++) {
        if (t->tex == handle) {
            resource_release_low_high_handles(t->tex);
            memset(t, 0, 0x10);
            break;
        }
    }
}

/* Lets go of every texture in id range n. The game's ids are split into ranges, each a first id and a count (the
   table D_00218DA0, the counts read through D_00218DA4): range 16 (0x10) is ids 0x3000 to 0x30FF, the cut scenes'
   pictures. Runs when a message scene ends (Msg_ReleaseForNext, range 16).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void release_asset_key_range_from_pair_table(s32 n) {
    release_assets_by_key_range(D_00218DA0[n].v, D_00218DA4[n].v);
}

/* Lets go of the three boot pictures (textures 1 to 3) and packs the free memory together (flCompact). Runs when the
   boot task ends (BootTask_End).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void release_common_ui_keys(void) {
    release_assets_by_key_range(1, UI_TEXTURES);
    flCompact();
}

/* Ends the boot task: lets go of its three boot pictures.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void BootTask_End(void) {
    release_common_ui_keys();
}

/* Loads the title screen's six pictures from demo_com.tex as textures 1 to 6 (their places in the unpacked file in
   the table D_00218E80, their ids in D_00218EA0) and writes each one's handle to tex. Runs when the title screen and
   character select start.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void load_demo_common_textures(s32 *tex) {
    char name[256];
    u32 out;
    u32 buf;
    s32 i;

    buf = (u32)gOptionsWorkMemory[0];
    out = buf + 0x100000;
    strcpy(name, "data\\rom\\scene\\pit_tex\\demo_com.tex");
    if (gfx_decode_image_dispatch(name, (void *)buf, 1, 0) != 0) {
        /* Unpack the file, then make each picture a texture and keep its handle. */
        lz_decompress_halfwords((u16 *)buf, (u16 *)out);
        for (i = 0; i < 6; i++) {
            rescache_alloc_load_variantA(D_00218EA0[i], out + D_00218E80[i]);
            *tex++ = rescache_lookup_current(D_00218EA0[i]);
        }
    }
}

/* Lets go of the title screen's pictures (textures 1 to 6 in File 1, 1 to 15 in File 2: the name has File 1's count)
   and packs the free memory together. Runs when the title screen is left for a game.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void release_common_ui_keys_1_to_6(void) {
#ifdef VERSION_F2
    release_assets_by_key_range(1, 0xF);
#else
    release_assets_by_key_range(1, 6);
#endif
    flCompact();
}

// src: PAL-SERVER 0x001D1610 GUESS (confidence: medium)
/* Lets go of the n character select pictures (textures from 0x4200) and packs the free memory together. Runs when
   character select closes.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void release_selection_textures(s32 n) {
    release_assets_by_key_range(0x4200, n);
    flCompact();
}

/* Sets the base id: the id that the next loads given id -1 use. Runs before a model's or a screen's pictures load.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void set_current_asset_registry_key(s32 base) {
    gAssetKeyBase = base;
}

/* Loads the character select screen's pictures (data\rom\scene\pit_tex\select.tex, named by D_00238560, packed) as
   textures 0x4200 onward: n pictures, at the places in offsets. Each texture's handle goes to tex. Runs when
   character select opens.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void load_selection_textures_key_4200(s32 *offsets, s32 *tex, s32 n) {
    u32 out;
    u32 buf;
    s32 i;

    set_current_asset_registry_key(0x4200);
    buf = (u32)gOptionsWorkMemory[0];
    out = buf + 0x100000;
    if (gfx_decode_image_dispatch(D_00238560, (void *)buf, 1, 0) != 0) {
        /* Unpack the file, then make each picture a texture and keep its handle. */
        lz_decompress_halfwords((u16 *)buf, (u16 *)out);
        for (i = 0; i < n; i++) {
            rescache_alloc_load_variantA(i + 0x4200, out + *offsets);
            *tex = rescache_lookup_current(i + 0x4200);
            offsets++;
            tex++;
        }
    }
}

/* Loads the event list (data\rom\scene\item_msg\evelist.dat) to addr, keeps its address in D_00306650 (the event
   list's place) and returns its size in bytes. Runs when a game's item messages and map load, and on the title's
   menus.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 load_item_message_event_list(u32 addr) {
    D_00306650[0] = addr;
    return gfx_decode_image_dispatch(D_00238190, (void *)addr, 1, 0);
}

/* Loads the special items' file (data\rom\scene\item_msg\spitem.dat) into buf and keeps its address in gMessageTable.
   Runs on the title's menus.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void load_special_item_message_table(void *buf) {
    gMessageTable[0] = buf;
    gfx_decode_image_dispatch(D_002381C0, buf, 1, 0);
}

/* Loads the item messages' file (data\rom\scene\item_msg\itmsg.dat) into buf and keeps its address in gLabelFile.
   Runs when a game's item messages and map load.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void load_item_message_text_table(void *buf) {
    gLabelFile[0] = buf;
    gfx_decode_image_dispatch(D_002381F0, buf, 1, 0);
}

// src: PAL-SERVER 0x001CB750 GUESS (confidence: high)
/* Makes a movie picture (a texture a movie plays into, Movie_CreateTexture(0)) under this id. w and h are only noted
   in the slot; the texture is made the same whatever they are. bpp 4 notes 4 bytes a pixel. Returns the cache slot,
   or 0 (none) when the cache is full or the texture cannot be made. Runs when a texture list names a movie picture
   (load_texture_list_file).
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese. */
TexSlot *rescache_alloc_load_type4(s32 id, s32 w, s32 h) {
    TexSlot *t = rescache_find_free_slot();

    if (t == NULL) {
        return NULL;
    }
    t->tex = Movie_CreateTexture(0);
    if (t->tex != 0) {
        t->id = id;
        t->w = w;
        t->h = h;
        t->bpp = 4;
        t->refs = 1;
        return t;
    }
    rescache_decref_and_free(t);
    return NULL;
}

/* Loads a picture file as texture id and returns its handle. mode's low half picks how: 0 a TIM2 file; 1 the same,
   packed when mode also has 0x10000; 2 a TIM2 already in memory (name is its address); 3 and 4 (the same) a file that
   carries its own id in its third word, reused when that id is loaded already. Only when the whole of mode is 0 to 2
   (so not a packed load, whose mode is above 0xFFFF) does id -1 take the base id and an id already loaded only count
   one more user; then the handle is the answer. For every other mode (3, 4 and packed loads) the answer is the id,
   not the handle. Returns 0 when it fails. Runs when a texture list loads and when the status screen opens.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 load_texture_file_by_id(const char *name, s32 id, s32 mode) {
    TexSlot *t;
    s32 *hdr;

    /* Modes 0 to 2: use the base id when asked, and reuse a loaded texture. */
    if (mode < 3) {
        if (id == -1) {
            id = gAssetKeyBase;
            if (id == -1) {
                return 0;
            }
        }
        if ((t = rescache_find_by_id_incref(id)) != NULL) {
            return t->tex;
        }
    }
    switch (mode & 0xFFFF) {
    case 0:
        /* A TIM2 file: load it and make the texture. */
        if (gfx_decode_image_dispatch(name, gTextureLoadBuffer, mode, 0) > 0) {
            t = rescache_alloc_load_variantA(id, (u32)gTextureLoadBuffer);
        }
        break;
    case 1:
        /* Packed: load it 1 MB on, then unpack it to the start of the load area. */
        if (mode & 0x10000) {
            if (gfx_decode_image_dispatch(name, gTextureLoadBuffer + 0x100000, mode, 0) <= 0) {
                break;
            }
            lz_decompress_halfwords((u16 *)(gTextureLoadBuffer + 0x100000), (u16 *)gTextureLoadBuffer);
        } else if (gfx_decode_image_dispatch(name, gTextureLoadBuffer, mode, 0) <= 0) {
            break;
        }
        t = rescache_alloc_load_variantA(id, (u32)gTextureLoadBuffer);
        break;
    case 2:
        /* A TIM2 already in memory. */
        t = rescache_alloc_load_variantA(id, (u32)name);
        break;
    case 3:
        /* The file's own id: reuse that texture if loaded, else make it. */
        t = NULL;
        if (gfx_decode_image_dispatch(name, gTextureLoadBuffer, mode, 0) > 0) {
            hdr = (s32 *)gTextureLoadBuffer + 2;
            if ((t = rescache_find_by_id_incref(*hdr)) == NULL) {
                t = rescache_alloc_load_variantA(*hdr, (u32)gTextureLoadBuffer);
            }
        }
        break;
    case 4:
        /* The same as mode 3. */
        if (gfx_decode_image_dispatch(name, gTextureLoadBuffer, mode, 0) > 0) {
            hdr = (s32 *)gTextureLoadBuffer + 2;
            if ((t = rescache_find_by_id_incref(*hdr)) == NULL) {
                t = rescache_alloc_load_variantA(*hdr, (u32)gTextureLoadBuffer);
            }
        }
        break;
    }
    if (t == NULL) {
        return 0;
    }
    /* Modes above 2 (3, 4 and packed loads) answer the id, the others the handle. */
    if (mode > 2) {
        return t->id;
    }
    return t->tex;
}

/* Builds a numbered picture or model file name, such as DATA\ROM\TEX\PL\HIGH\HP05.TEX: kind 0 a texture, 1 a model;
   prefix is the folder and letters, n the number (two digits, three from 100: the patterns "%s%s%02d" and "%s%s%03d",
   D_00237F50 and D_00237F60). Returns the shared name buffer. Runs from build_texture_file_name.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
char *build_numbered_asset_name(s32 kind, s32 n, const char *prefix) {
    if (n < 100) {
        sprintf(gAssetFileName, D_00237F50, gAssetNamePrefixes[kind], prefix, n);
    } else {
        sprintf(gAssetFileName, D_00237F60, gAssetNamePrefixes[kind], prefix, n);
    }
    if (kind == 0) {
        strcat(gAssetFileName, kTexSuffix);
    }
    return gAssetFileName;
}

/* Builds a numbered picture or model file name with a second number, such as PL\LOW\P05_02 (the character and its
   version). When n has its top bit (0x8000) set, the second number is left out. Returns the shared name buffer. Runs
   from build_texture_file_name.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
char *build_numbered_asset_name_sub(s32 kind, s32 n, s32 sub, const char *prefix) {
    if (n & 0x8000) {
        if ((n & ~0x8000) < 100) {
            sprintf(gAssetFileName, D_00237F50, gAssetNamePrefixes[kind], prefix, n & 0x7FFF);
        } else {
            sprintf(gAssetFileName, D_00237F60, gAssetNamePrefixes[kind], prefix, n & 0x7FFF);
        }
    } else if (n < 100) {
        sprintf(gAssetFileName, D_00237F78, gAssetNamePrefixes[kind], prefix, n, sub);
    } else {
        sprintf(gAssetFileName, D_00237F88, gAssetNamePrefixes[kind], prefix, n, sub);
    }
    if (kind == 0) {
        strcat(gAssetFileName, kTexSuffix);
    }
    return gAssetFileName;
}

/* Builds the file name of the current room's texture list: ST\R<scenario>\R<scenario><room><room variant> (.TEX for
   kind 0). Returns the shared name buffer. Runs from build_texture_file_name as a room's pictures or models load.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
char *build_room_texture_file_name(s32 kind) {
    sprintf(gAssetFileName, D_00237FA0, gAssetNamePrefixes[kind], gOptions.scenario, gOptions.scenario,
            gOptions.room,
            gOptions.roomVariant);
    if (kind == 0) {
        strcat(gAssetFileName, kTexSuffix);
    }
    return gAssetFileName;
}

/* Builds the file name ST\R<room>\E<room><a><b> (.TEX for kind 0), where n holds two numbers: a = n / 256 and b = n's
   remainder after dividing by 256. Returns the shared name buffer. Runs from build_texture_file_name.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
char *build_room_asset_name(s32 room, u32 n, s32 kind) {
    sprintf(gAssetFileName, D_00237FC0, gAssetNamePrefixes[kind], room, room, (n >> 8) & 0xFF, n & 0xFF);
    if (kind == 0) {
        strcat(gAssetFileName, kTexSuffix);
    }
    return gAssetFileName;
}

/* Builds the file name of effect n: EFFECT\ef<n> (.TEX for kind 0). Returns the shared name buffer. Runs from
   build_texture_file_name as a scenario's effect pictures load.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
char *Effect_MakeFileName(s32 n, s32 kind) {
    sprintf(gAssetFileName, D_00237FE0, gAssetNamePrefixes[kind], n);
    if (kind == 0) {
        strcat(gAssetFileName, kTexSuffix);
    }
    return gAssetFileName;
}

/* Builds the file name of effect list n: EFFECT\def<n> (.TEX for kind 0). Returns the shared name buffer. What a
   "def" file holds is not known yet. Runs from build_texture_file_name.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
char *Effect_MakeDefFileName(s32 n, s32 kind) {
    sprintf(gAssetFileName, D_00237FF0, gAssetNamePrefixes[kind], n);
    if (kind == 0) {
        strcat(gAssetFileName, kTexSuffix);
    }
    return gAssetFileName;
}

#ifdef VERSION_F2   /* File 2's names for the tables and functions build_texture_file_name uses */
#define D_0023A09C D_002495B8
#define D_0023A0C0 D_00249608
#define D_00238008 D_002472E8
#define D_00238018 D_002472F8
#define D_00238020 D_00247300
#define D_00238030 D_00247310
#define D_00238038 D_00247318
#define D_00238040 D_00247320
#define D_00238050 D_00247330
#define D_002187F0 D_0021F420
#define D_00218AB0 D_0021F710
#define D_00218A30 D_0021F680
#define D_00218D20 D_0021F9A0
#define D_00238058 D_00247338
#define D_00238068 D_00247348
#define Effect_MakeFileName Effect_MakeFileNameF2
#define Effect_MakeDefFileName Effect_MakeDefFileNameF2
#define D_0023A0A0 D_002495BC
#endif

/* Returns the file name for a texture (kind 0) or a model (kind 1) by its id range; arg's low half is the number, its
   high half a second number. alt picks the player's EP models over the P ones. Returns 0 (none) for an id in no
   range. Runs whenever a picture list or a model file loads (characters, enemies, rooms, effects, cut scenes). Each
   range reads its names from a table of its own (the D_ names below) or builds them.

   Ranges (hex, with decimal): 0x100 (256) to 0xFEF named files; 0x1000 (4096) players and people, low detail (with a
   second number); 0x1100 (4352) players, high detail; 0x1200 (4608) enemies (a list per game); 0x1300 (4864) enemies'
   HE files; 0x1400 (5120) people (NPC: characters the game controls), low detail; 0x1600 (5632) people, high detail;
   0x1800 (6144) the room; 0x2000 (8192) effects; 0x2100 (8448) room files by room and number; 0x2400 (9216) effect
   lists; 0x2A00 (10752) per-scenario lists (by the second number); 0x3000 (12288) cut scene lists; 0x2500 (9472) one
   more named list.
   Name: worked out from what it does.

   How the games differ: in the 0x2A00 range File 2 has lists for more scenarios (by the second number).

   Games: Both games.
   Versions: Japanese. */
char *build_texture_file_name(s32 id, u32 arg, s32 kind, s32 alt) {
    u32 sub = (arg & 0xFFFF0000) >> 16;

    if (id >= 0x100 && id < 0xFF0) {
        if (kind == 0) {
            return D_0023A09C[arg & 0xFFFF];
        }
        return D_0023A0C0[arg & 0xFFFF];
    }
    /* Players and people, low detail. Bit 0x8000 picks the people (NPC) folders, else the players' (PL). */
    if (id >= 0x1000 && id < 0x1100) {
        if (arg & 0x8000) {
            if (kind == 0) {
                return build_numbered_asset_name_sub(kind, arg & 0xFFFF, sub, D_00238008);
            }
            return build_numbered_asset_name_sub(kind, arg & 0xFFFF, sub, D_00238018);
        }
        if (kind == 0) {
            return build_numbered_asset_name_sub(kind, arg & 0xFFFF, sub, D_00238020);
        }
        if (alt == 0) {
            return build_numbered_asset_name_sub(kind, arg & 0xFFFF, sub, D_00238030);
        }
        return build_numbered_asset_name_sub(kind, arg & 0xFFFF, sub, D_00238038);
    }
    /* Players, high detail. */
    if (id >= 0x1100 && id < 0x1200) {
        if (kind == 0) {
            return build_numbered_asset_name(kind, arg & 0xFFFF, D_00238040);
        }
        return build_numbered_asset_name(kind, arg & 0xFFFF, D_00238050);
    }
    /* Enemies: a fixed list of names. */
    if (id >= 0x1200 && id < 0x1300) {
        if (kind == 0) {
            return D_002187F0[arg & 0xFFFF];
        }
        return D_00218AB0[arg & 0xFFFF];
    }
    /* Enemies' HE files: a fixed list of names. */
    if (id >= 0x1300 && id < 0x1400) {
        if (kind == 0) {
            return D_00218A30[arg & 0xFFFF];
        }
        return D_00218D20[arg & 0xFFFF];
    }
    /* People (NPC), low detail. */
    if (id >= 0x1400 && id < 0x1600) {
        if (kind == 0) {
            return build_numbered_asset_name(kind, arg & 0xFFFF, D_00238008);
        }
        return build_numbered_asset_name(kind, arg & 0xFFFF, D_00238018);
    }
    /* People (NPC), high detail. */
    if (id >= 0x1600 && id < 0x1800) {
        if (kind == 0) {
            return build_numbered_asset_name(kind, arg & 0xFFFF, D_00238058);
        }
        return build_numbered_asset_name(kind, arg & 0xFFFF, D_00238068);
    }
    /* The current room. */
    if (id >= 0x1800 && id < 0x2000) {
        return build_room_texture_file_name(kind);
    }
    /* A room's file by room and number. */
    if (id >= 0x2100 && id < 0x2400) {
        return build_room_asset_name(sub, arg & 0xFFFF, kind);
    }
    /* Effects. */
    if (id >= 0x2000 && id < 0x2100) {
        return Effect_MakeFileName(arg & 0xFFFF, kind);
    }
    /* Effect lists. */
    if (id >= 0x2400 && id < 0x2500) {
        return Effect_MakeDefFileName(arg & 0xFFFF, kind);
    }
    /* Per-scenario lists: the second number is the scenario's number (include/enums/scenario.h: 1 Outbreak, 2
       Hellfire, 6 End of the Road, 10 Underbelly, 15 Desperate Times, 20 Training Ground, 21 to 23 Showdown 1 to 3,
       26 Flashback, 27 Elimination 3, 28 The Hive, 29 and 30 Elimination 1 and 2, 35 Below Freezing Point, 40 Wild
       Things, 41 Decisions, Decisions; 0 and 24 are not named yet) and picks its list; any other scenario gets a
       default one. */
    if (id >= 0x2A00 && id < 0x3000) {
#ifdef VERSION_F2
        if (kind == 0) {
            switch (sub) {
            case 0:
                return D_002495B0[arg & 0xFFFF];
            case 1:
                return D_00249570[arg & 0xFFFF];
            case 2:
                return D_00249574[arg & 0xFFFF];
            case 6:
                return D_00249578[arg & 0xFFFF];
            case 10:
                return D_0024957C[arg & 0xFFFF];
            case 15:
                return D_00249580[arg & 0xFFFF];
            case 20:
                return D_00249584[arg & 0xFFFF];
            case 21:
                return D_00249588[arg & 0xFFFF];
            case 22:
                return D_0024958C[arg & 0xFFFF];
            case 23:
                return D_00249590[arg & 0xFFFF];
            case 24:
                return D_00249594[arg & 0xFFFF];
            case 26:
                return D_00249598[arg & 0xFFFF];
            case 27:
                return D_0024959C[arg & 0xFFFF];
            case 28:
                return D_002495A0[arg & 0xFFFF];
            case 29:
                return D_002495A4[arg & 0xFFFF];
            case 30:
                return D_002495A8[arg & 0xFFFF];
            case 35:
                return D_002495AC[arg & 0xFFFF];
            case 40:
                return D_002495B0[arg & 0xFFFF];
            case 41:
                return D_002495B4[arg & 0xFFFF];
            default:
                return D_00249594[arg & 0xFFFF];
            }
        }
        switch (sub) {
        case 0:
            return D_00249600[arg & 0xFFFF];
        case 1:
            return D_002495C0[arg & 0xFFFF];
        case 2:
            return D_002495C4[arg & 0xFFFF];
        case 6:
            return D_002495C8[arg & 0xFFFF];
        case 10:
            return D_002495CC[arg & 0xFFFF];
        case 15:
            return D_002495D0[arg & 0xFFFF];
        case 20:
            return D_002495D4[arg & 0xFFFF];
        case 21:
            return D_002495D8[arg & 0xFFFF];
        case 22:
            return D_002495DC[arg & 0xFFFF];
        case 23:
            return D_002495E0[arg & 0xFFFF];
        case 24:
            return D_002495E4[arg & 0xFFFF];
        case 26:
            return D_002495E8[arg & 0xFFFF];
        case 27:
            return D_002495EC[arg & 0xFFFF];
        case 28:
            return D_002495F0[arg & 0xFFFF];
        case 29:
            return D_002495F4[arg & 0xFFFF];
        case 30:
            return D_002495F8[arg & 0xFFFF];
        case 35:
            return D_002495FC[arg & 0xFFFF];
        case 40:
            return D_00249600[arg & 0xFFFF];
        case 41:
            return D_00249604[arg & 0xFFFF];
        default:
            return D_002495E4[arg & 0xFFFF];
        }
#else
        if (kind == 0) {
            switch (sub) {
            case 0:
                return D_0023A080[arg & 0xFFFF];
            case 1:
                return D_0023A080[arg & 0xFFFF];
            case 2:
                return D_0023A084[arg & 0xFFFF];
            case 24:
                return D_0023A088[arg & 0xFFFF];
            case 26:
                return D_0023A08C[arg & 0xFFFF];
            case 28:
                return D_0023A090[arg & 0xFFFF];
            case 35:
                return D_0023A094[arg & 0xFFFF];
            case 41:
                return D_0023A098[arg & 0xFFFF];
            default:
                return D_0023A088[arg & 0xFFFF];
            }
        }
        switch (sub) {
        case 0:
            return D_0023A0A4[arg & 0xFFFF];
        case 1:
            return D_0023A0A4[arg & 0xFFFF];
        case 2:
            return D_0023A0A8[arg & 0xFFFF];
        case 24:
            return D_0023A0AC[arg & 0xFFFF];
        case 26:
            return D_0023A0B0[arg & 0xFFFF];
        case 28:
            return D_0023A0B4[arg & 0xFFFF];
        case 35:
            return D_0023A0B8[arg & 0xFFFF];
        case 41:
            return D_0023A0BC[arg & 0xFFFF];
        default:
            return D_0023A0AC[arg & 0xFFFF];
        }
#endif
    }
    /* Cut scene lists. */
    if (id >= 0x3000 && id < 0x3100) {
        if (kind == 0) {
            return D_00320F50[arg & 0xFFFF];
        }
        return D_00320B50[arg & 0xFFFF];
    }
    if (id >= 0x2500 && id < 0x2510) {
        return D_0023A0A0[arg & 0xFFFF];
    }
    return NULL;
}

// src: PAL-SERVER 0x001CCB10 GUESS (confidence: high)
/* Answers whether a file is one of the two movie pictures: 0x40 (64 pixels) for MOVIE64.TM2, 0x80 (128) for
   MOVIE128.TM2, -1 for any other file. Only the name after the last \ counts, in capitals. Runs for each picture of
   a texture list (load_texture_list_file).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Movie_GetTextureSize(const char *path) {
    char name[256];

    strcpy(name, strrchr(path, '\\') + 1);
    strupr(name);
    if (strcmp(name, D_00238070) == 0) {
        return 0x40;
    }
    if (strcmp(name, D_00238080) == 0) {
        return 0x80;
    }
    return -1;
}

/* Loads every picture a texture list file names, as textures id, id + 1 and on (-1: start at the base id). The list
   comes from build_texture_file_name(id, arg); it has one picture name per line, and each is loaded from the list's own
   folder as a .TM2 file. A movie picture gets an empty movie texture instead, always under id 0xFF0 (the movie
   pictures' range). Runs when a character's, a room's, the effects' or a cut scene's pictures load.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void load_texture_list_file(u32 arg, s32 id) {
    char dir[256];
    char path[256];
    char line[256];
    s32 size;
    s32 pos;
    char *s;
    char *list;
    char *q;
    s32 c;
    char *p;
    s32 movie;

    if (id == -1) {
        id = gAssetKeyBase;
        if (id == -1) {
            return;
        }
    }
    /* Find the list file and keep its folder for the pictures' names. */
    list = build_texture_file_name(id, arg, 0, 0);
    if (list != NULL && strlen(list) != 0) {
        strcpy(dir, list);
        strrchr(dir, '\\')[1] = 0;
        s = (char *)gTextureListBuffer;
        size = gfx_decode_image_dispatch(list, s, 1, 0);
        pos = 0;
        if (size != 0) {
            /* Each line: copy it out, stopping at the end of the file. */
            for (;;) {
                strcpy(path, dir);
                p = line;
                while ((c = *s) != '\n' && c != 0) {
                    pos++;
                    *p = c;
                    s++;
                    p++;
                    if (pos >= size) {
                        return;
                    }
                }
                *p = 0;
                s++;
                pos++;
                /* Cut the name at its dot (or comma); an empty line ends the list. */
                q = strrchr(line, '.');
                if (q == NULL) {
                    q = strrchr(line, ',');
                    if (q != NULL) {
                        *q = 0;
                    }
                } else {
                    *q = 0;
                }
                if (strlen(line) == 0) {
                    return;
                }
                /* Keep only the part after the last /, then add the folder and .TM2. */
                q = strrchr(line, '/');
                if (q != NULL) {
                    strcat(path, q + 1);
                } else {
                    strcat(path, line);
                }
                strcat(path, gTm2Suffix);
                /* A movie picture gets an empty movie texture (id 0xFF0); any other is loaded as a plain TIM2 file
                   (mode 1, not packed: no 0x10000). */
                movie = Movie_GetTextureSize(path);
                if (movie < 0) {
                    load_texture_file_by_id(path, id, 1);
                } else {
                    rescache_alloc_load_type4(0xFF0, movie, movie);
                }
                id++;
            }
        }
    }
}

/* Loads the scenario's effect pictures (texture list 0x2000) when the game reads loose files rather than its archives
   (the release always uses archives, so it does nothing there). Runs when a game's effects load
   (Effects_LoadTextureLists).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void load_effect_texture_list(void) {
    if (gOptions.useArchives == 0) {
        load_texture_list_file(gOptions.scenario, 0x2000);
    }
}

/* Loads the scenario's effect list pictures (texture list 0x2400) when the game reads loose files rather than its
   archives (the release always uses archives). Runs when a message scene's resources load (Msg_LoadResources).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void load_effect_texture_list_2(void) {
    if (gOptionsUseArchives[0] == 0) {
        load_texture_list_file(gOptionsScenario[0], 0x2400);
    }
}

/* Loads the one list of the 0x2500 range (list 0; its file name is the single entry of D_0023A0A0). Which pictures
   it holds is not known yet. Runs when a game's effects load (Effects_LoadTextureLists).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void load_default_texture_list_at_key_2500(void) {
    load_texture_list_file(0, 0x2500);
}

/* Loads cut scene n's pictures (texture list 0x3000 + n x 8) when the game reads loose files rather than its archives
   (the release always uses archives). Runs when a message scene's resources load (Msg_LoadResources).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void load_cutscene_texture_list_key_3000(u8 n) {
    if (gOptionsUseArchives[0] == 0) {
        load_texture_list_file(n, n * 8 + 0x3000);
    }
}

/* Makes a texture from the TIM2 picture at tim under this id (-1: the base id) and returns its handle. When the id is
   loaded already it only counts one more user. Runs as a character's or a bundle's pictures load (the NBD loaders).
   @bug: when the cache is full, rescache_alloc_load_variantA answers none (0) and the last line reads its picture
   anyway.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 register_texture_bytes(u32 tim, s32 id) {
    TexSlot *t;

    if (id == -1) {
        id = gAssetKeyBase;
        if (id == -1) {
            return 0;
        }
    }
    if ((t = rescache_find_by_id_incref(id)) != NULL) {
        return t->tex;
    }
    t = rescache_alloc_load_variantA(id, tim);
    return t->tex;
}

/* Returns the base id: the id that loads given id -1 use. Runs as a character's or a bundle's pictures load.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 get_current_asset_registry_key(void) {
    return gAssetKeyBase;
}

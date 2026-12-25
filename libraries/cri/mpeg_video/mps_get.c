// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > mps_get.c */
/* CRI ADX and Sofdec, from fzero-gx-decomp (CC0): src/rel/movie_module/mps_get.c.
   Words used here: a header is the short description in front of each part of a movie (the whole movie, a group of
   pictures, one picture); the stream splitter (MPS) sorts the picture and sound packets of a movie file apart; error
   numbers starting 0xFF are CRI's (listed in libraries/README.md).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
/* The fn_12_ names come from F-Zero GX's decomp, which names functions by their place in its program: fn_12_6C78 is
   MPSLIB_CheckHn (the "is this a splitter in use?" check) and fn_12_6D5C is MPSLIB_SetErr (records an error); the two
   lines below swap our names in. The record types named fn_12_68D4_... and fn_12_696C_... are the stream splitter's
   record, as seen by MPS_GetLastSysHd (fn_12_68D4) and MPS_GetSysHd (fn_12_696C). */
#define fn_12_6C78 MPSLIB_CheckHn
#define fn_12_6D5C MPSLIB_SetErr
#include "cri/types_3.h"

typedef struct fn_12_68D4_MovieValues {
    u32 value_00;
    u32 value_04;
    u32 value_08;
    u32 value_0c;
    u32 value_10;
    u32 value_14;
    u32 value_18;
    u32 value_1c;
} fn_12_68D4_MovieValues;

typedef struct fn_12_68D4_MovieModule {
    u8 _pad00[0x20];
    fn_12_68D4_MovieValues values;
} fn_12_68D4_MovieModule;

typedef struct fn_12_696C_MovieValues {
    u32 value_00;
    u32 value_04;
    u32 value_08;
    u32 value_0c;
    u32 value_10;
    u32 value_14;
    u32 value_18;
    u32 value_1c;
} fn_12_696C_MovieValues;

typedef struct fn_12_696C_MovieModule {
    u8 _pad00[0x40];
    fn_12_696C_MovieValues values[1];
} fn_12_696C_MovieModule;

extern s32 fn_12_6C78(u32 arg0);
extern int fn_12_6D5C(int arg0, int arg1);

typedef struct {
    u32 value[8];
} MpsPketHd;

typedef struct {
    u8 _pad00[0xA0];
    MpsPketHd pket;
} MpsPketModule;

/* Copies out the last system header (the list of what streams a movie file holds) a stream splitter read. The game
   calls it only from code we have not turned into C yet. Out: 0, or error 0xFF020202 when the record is not a
   splitter in use.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: FZERO src/rel/movie_module/mps_get.c fn_12_68D4 (the same bytes as this function, under the donor's name)
int MPS_GetLastSysHd(fn_12_68D4_MovieModule *module, fn_12_68D4_MovieValues *result) {
    if (fn_12_6C78( (u32)(fn_12_68D4_MovieModule *)(module))) {
        return fn_12_6D5C(0, 0xff020202);
    }
    *result = module->values;
    return 0;
}

/* Copies out one of the three system headers a stream splitter keeps, filed by kind (MPS_DecHd): 0 a movie with
   sound, 1 pictures only, 2 neither. Runs while a movie plays, when the decoder reads the splitter's details
   (sfmps_SetMpsRaw). In: `index`, which one. Out: 0, or error 0xFF020202 when the record is not a splitter in use.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: FZERO src/rel/movie_module/mps_get.c fn_12_696C (the same bytes as this function, under the donor's name)
int MPS_GetSysHd(fn_12_696C_MovieModule *module, fn_12_696C_MovieValues *result, int index) {
    if (fn_12_6C78( (u32)(fn_12_696C_MovieModule *)(module))) {
        return fn_12_6D5C(0, 0xff020202);
    }
    *result = module->values[index];
    return 0;
}

/* Copies out the last packet header (the header in front of each small packet of a movie) a stream splitter read.
   The game calls it only from code we have not turned into C yet. Out: 0, or error 0xFF020203 when the record is not
   a splitter in use.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
int MPS_GetPketHd(MpsPketModule *module, MpsPketHd *result) {
    if (fn_12_6C78((u32)module)) {
        return fn_12_6D5C(0, 0xff020203);
    }
    *result = module->pket;
    return 0;
}

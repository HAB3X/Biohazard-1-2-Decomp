/* BOTH GAMES | include > menus_in_game_decls.h */
#ifndef MENUS_IN_GAME_DECLS_H
#define MENUS_IN_GAME_DECLS_H

#include "common.h"

/* The recorded voice of a message, by the message's key ("AA_BB_C"). */
typedef struct {
    char *key;
    char *name;
} DemoName;

/* A scenario's voices. */
typedef struct {
    s32 scenario;       /* negative ends the list */
    DemoName *names;    /* NULL key ends it */
} ScenarioVoices;

extern ScenarioVoices D_006FE340[];

extern char D_0070D878[]; /* "%s%s.adx" */
extern char D_0070D888[]; /* "demo\\" */

extern u8 *D_00755928[];
extern u8 D_24A3D4[2];
extern u8 *D_0070E2A4[];
extern u8 D_24A618[2];
extern u8 D_24A61C[2];
extern char D_0070D868[]; /* "%02d_%02d_%d" */

#endif

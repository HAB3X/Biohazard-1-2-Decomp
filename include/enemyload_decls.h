/* BOTH GAMES | include > enemyload_decls.h */
#ifndef ENEMYLOAD_DECLS_H
#define ENEMYLOAD_DECLS_H

#include "common.h"
#include "enemy.h"
#include "model.h"

extern s32 gAssetKeyBase; /* texture id base for the next loads */
extern u8 *gTextureListBuffer;
extern Slot1468 *D_0023BC84;
extern char D_00238138[]; /* "EM\\%s" */
extern char D_00238140[]; /* "NPC\\%s" */
extern char D_00238148[]; /* "_N.AMO" */
extern char D_00238150[]; /* "%se%02d_%03d.bin" */
extern char D_00238170[]; /* "..\\data\\rom\\motion\\enemy\\" */
void set_model_load_render_state(void);
extern u8 D_0048C030[];
extern ThingKind D_00357E60[];
extern char *D_00358050[]; /* motion files by def unk2 */
void load_held_item_model(u8 held, u8 model);

/* The number of an enemy type's motion file: a byte in File 1, 16 bits in File 2. */
#ifdef VERSION_F2
typedef u16 EnemyMotionKind;
#else
typedef u8 EnemyMotionKind;
#endif

#endif

// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "script.h"
#include "object.h"
#include "item.h"
#include "message.h"
#include "job.h"
#include "zone.h"
#include "gamedecl.h"

void Item_TakeFromHolder(s16 a);
s32 f2_func_0066CC60(u32 *args);

/* Script command: takes an item from its holder. */
s32 f2_func_0066CC60(u32 *args) {
    Item_TakeFromHolder(*(s16 *)args);
    return 0;
}

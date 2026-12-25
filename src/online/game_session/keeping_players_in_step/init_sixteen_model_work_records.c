// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | online > game session > keeping players in step > init_sixteen_model_work_records.c */
/* Gets the extra people of a cutscene ready. One function, called when a cutscene is loaded (message_load.c). It
   sits with the online code, but the cutscene loader is what calls it.
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "task.h"
#include "game.h"
#include "object.h"
#include "message.h"
#include "gamedecl.h"

/* init_sixteen_model_work_records: makes room for the 16 extra actors of a cutscene. The short scripted cutscenes
   ("messages" in this code) have up to 16 actors of their own, besides the players and enemies of the room. Each has a
   full actor record (4,512 bytes, 0x11A0: everything the game keeps about one actor). `o` is the memory for 16 such
   records. When a cutscene is playing, the function tells the cutscene where they are (the cutscene's notes keep the
   place as gMsgWork.things), wipes each one, and sets each one's type byte to 10 (what kind of actor type 10 is has not
   been read yet). When no cutscene is playing it does nothing. Nothing comes out. Runs when a cutscene's actors are
   cleared, before it loads (Msg_ClearActors).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void init_sixteen_model_work_records(DrawObjFull *o) {
    u8 *p;
    s32 i;

    if (gGame.msgPlaying != 0) {
        gMsgWork.things = o;
        for (i = 0, p = (u8 *)o; i < 16; i++, p += 0x11A0) {
            memset(p, 0, 0x11A0);
            p[2] = 10;
        }
    }
}

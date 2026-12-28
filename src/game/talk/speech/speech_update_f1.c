// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* FILE 1 ONLY | game > talk > speech > speech_update_f1.c */
/* One function of File 1: Speech_Update. */

#include "common.h"
#include "ver.h"
#include "game.h"
#include "object.h"
#include "ctrl.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"
#include "speech_update_f1_decls.h"

/* Used by the US and PAL code below only. */
s32 classify_font_char_span(u8 *s);

#ifdef VERSION_F1_PAL
#define SPEECH_TWO_BYTES(p) ((classify_font_char_span(p) & 3) > 1)
#else
#define SPEECH_TWO_BYTES(p) (check_code(*(p)) == 0)
#endif


/* Every frame (from Speech_UpdateAll), plays speech s on screen on channel ch (0 our own player's; 1 the others',
   one line lower): each line of its text fades in over 8 frames (about a quarter of a second at 30 a second),
   appears letter by letter in the middle of the screen with the speaker's voice, stays for the line's time, fades
   out over 8 frames, then the next line starts. When the speaker's garble number (at 0xDB8; what sets it is not
   known yet) is not 0, some letters are replaced by a garble mark, unless the text is shown whole. A line is cut
   short in its last second when another speech waits behind it on its channel.
   Code note: a draft (written but not yet rebuilding the original exactly): its compiled code is 405 steps where
   the original's is 409, with numbers in other working slots and some steps in another order, so the game uses
   the original's code.
   Steps (s->unk2): 0 count the lines, then on into 1; 1 set up a line (length, centre, voice, garble), then on
   into 2; 2 fade in; 3 hold until all letters show and the time runs out; 4 fade out, then the next line or the end.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Speech_Update(Speech *s, s32 ch) {
    u8 *p;
    DrawObjFull *who = s->who;
    s32 n;
    s32 j;
    s32 i;
    s32 step;
    s32 r;
    s32 left;
    s32 c;

    switch (s->unk2) {
    case 0:
        s->unk2 = 1;
        n = 0;
        p = s->text;
        for (;;) {
            c = *p++;
            if (c == 0) {
                break;
            }
            if (c == '\n') {
                n++;
            }
        }
        s->lines = n;
        s->line = 0;
        who->unk1075 = s->unk92;
        /* fall through */
    case 1:
        s->fade = 8;
        s->alpha = 0;
        s->unk2 = 2;
        s->wait = 0;
        s->shown = 0;
        s->unk4 = s->unk6;
        memset(s->buf, 0, 0x40);
        s->len = Talk_GetLineLength(Talk_FindLine(s->text, s->line));
        s->x = 0x140 - s->len * 10 / 2;
        if (ch == 1) {
            request_actor_voice_stream(s->who, 0, s->unk58);
        } else if (gTalkWork.unkB8 == NULL) {
            request_actor_voice_stream(s->who, 0, s->unk58);
        } else if (*(s16 *)((u8 *)gTalkWork.unkB8 + 0x58) >= 0) {
            request_actor_voice_stream(s->who, 0, s->unk58);
        }
        p = s->text;
        s->chars = 0;
        memset(s->garbled, 0, 0x20);
        for (i = 0; i < s->len; s->chars++) {
#ifdef VERSION_F1_PAL
            /* SLES_515.89 asks the font how many bytes the letter takes (its text has accented letters), where
               the Japanese disc tests the first byte itself. */
            i += classify_font_char_span(p) & 3;
#else
            if (check_code(*p) == 0) {
                i += 2;
            } else {
                i += 1;
            }
#endif
        }
        if (s->chars > 2) {
            left = 0;
            if (s->who != NULL && *(s32 *)s->who->unkDB8 != 0) {
                s->unk65 = (s32)(D_00239CF0 * (f32)s->chars);
                if (s->unk67 == 0) {
                    left = s->unk65 + (random_number(1) & 1);
                } else {
                    left = s->unk65 = 0;
                }
            }
            while (left != 0) {
                s16 chars = s->chars;
                if (chars <= 1) {
                    break;
                }
                r = (random_number(1) & 0xFFFF) % chars;
                if (r != 0 && r < chars) {
                    left--;
                    if (s->garbled[r] == 0) {
                        s->garbled[r] = 1;
                    }
                }
            }
        }
        s->at = 0;
        /* fall through */
    case 2:
        if (--s->fade < 0) {
            s->unk2 = 3;
            s->fade = 0;
            s->alpha = 0x80;
        } else {
            s->alpha += 0x10;
            if (s->alpha > 0x80) {
                s->alpha = 0x80;
            }
        }
        break;
    case 3:
        if (s->shown >= s->len) {
            if (--s->unk4 < 0) {
                s->fade = 8;
                s->unk2 = 4;
            }
        }
        break;
    case 4:
        if (--s->fade < 0) {
            s->line++;
            if (s->line < s->lines) {
                s->unk2 = 1;
            } else {
                s->active = 0;
                who->unk1075 = 0;
            }
            s->fade = 0;
            s->alpha = 0;
            deactivate_queued_messages_by_text(s->buf);
            return;
        }
        s->alpha -= 0x10;
        if (s->alpha > 0x80) {
            s->alpha = 0;
        }
        break;
    }

    s->wait--;
    step = 0;
    if (s->wait < 0) {
        s->wait = 0;
        step = 1;
    }
    deactivate_queued_messages_by_text(s->buf);
    if (step != 0) {
        memset(s->buf, 0, 0x40);
        p = s->text;
        memcpy(s->buf, s->name, 4);
        j = 0;
        if (s->unk67 != 0) {
            memcpy(s->buf + 4, p, s->shown);
        } else {
            i = 0;
            while (j < s->shown) {
                u8 *q = s->text + j;
                if (SPEECH_TWO_BYTES(q)) {
                    if (s->garbled[i] != 0) {
                        memcpy(s->buf + 4 + j, D_0023AFB8, 2);
                        j += 2;
                    } else {
                        memcpy(s->buf + 4 + j, q, 2);
                        j += 2;
                    }
                    i++;
                } else {
                    memcpy(s->buf + 4 + j, q, 1);
                    j += 1;
                    i++;
                }
            }
        }
        p += s->shown;
        if (s->shown < s->len) {
            if (SPEECH_TWO_BYTES(p)) {
                if (s->garbled[s->at] != 0) {
                    memcpy(s->buf + 4 + s->shown, D_0023AFB8, 2);
                } else {
                    memcpy(s->buf + 4 + s->shown, p, 2);
                }
                s->shown += 2;
            } else {
                memcpy(s->buf + 4 + s->shown, p, 1);
                s->shown += 1;
            }
            s->at++;
        }
    }
    if (func_006AC490() == 0) {
        if (ch == 0) {
            create_priority1_text_message_alpha(s->x, 0x140, 1, 0x14, s->buf, s->alpha);
        } else {
            create_priority1_text_message_alpha(s->x, 0x15A, 1, 0x14, s->buf, s->alpha);
        }
    }
    if (s->unk4 < 0x1E && (&D_0023BF78)[ch] > 1) {
        Speech *t = D_00718AC0[ch][1];
        if (t != NULL && t->active != 0) {
            s->unk4 = 0;
        }
    }
}

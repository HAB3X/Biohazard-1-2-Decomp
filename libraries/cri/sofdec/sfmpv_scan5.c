// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfmpv_scan5.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmpv.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "cri/sfd_ob.h" /* Outbreak's layout */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/mwply_ob.h" /* Outbreak's layout */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "cri/sfdply.h"
#include "cri/mpv.h"
#include "cri/string_2.h"
#include "cri/mps.h"
#include "cri/uty.h"
#include "cri/stddef_2.h"
#include "cri/sfd.h"

extern SfdMpvCond sfmpv_para;

extern SfdMpvWorkBufs sfmpv_rfb_adr_tbl;

extern SfdMpvFrameBufs sfmpv_ta_adr_tbl;

int sfmpv_Nfrm2Pts(int count, int rate);

int sfmpv_DetectTcErr(SfdPly *player, M2vPicAtr *pic);

void sfmpv_DoReformTc(SfdPly *player, M2vPicAtr *pic, long long id, int flag);

int sfmpv_DestroySub(void *handle);

void sfmpv_ReformTc(SfdPly *player, M2vPicAtr *pic, long long a, int b);

/* Turns a number of pictures into time-stamp units, for a picture rate given in thousandths of pictures a second.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c sfmpv_Nfrm2Pts
int sfmpv_Nfrm2Pts(int count, int rate)  {
    return UTY_MulDiv(count, 22500000, rate);
}

/* Decides whether a picture's time code needs rebuilding, and rebuilds it if so. Rebuilding switches itself on (and
   stays on) when the file gives time stamps, when the picture has no group header, or when the time code is found to
   be wrong.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c sfmpv_ReformTc
void sfmpv_ReformTc(SfdPly *player, M2vPicAtr *pic, long long a, int b)  {
    int enabled = SFSET_GetCond(player, 52);
    if (enabled == 0) {
        if (a >= 0 || pic->gsc_count == 0 /* Outbreak's doesn't test repeat_first_field */
            || (b != 0 && sfmpv_DetectTcErr(player, pic) != 0)) {
            enabled = 1;
            SFSET_SetCond(player, 52, 1);
        }
    }
    if (enabled == 1) {
        sfmpv_DoReformTc(player, pic, a, b);
    }
}

int sfmpv_DetectTcErr(SfdPly *player, M2vPicAtr *pic);

void sfmpv_DoReformTc(SfdPly *player, M2vPicAtr *pic, long long id, int flag);

// src: DW4 src/cri/sfmpv.c SFMPV_Destroy (the same bytes as this function, under the donor's name)
extern int sfmpv_fps_round[];
void Sofdec_repack_timecode_words(int *src, int *dst);
/* match: unprototyped, so sfmpv_DoReformTc passes its 64-bit PTS whole; sfmpv_Pts2Tc takes an int */
void sfmpv_Pts2Tc();
int UTY_MulDivRound(int a, int b, int c);
extern int SFTIM_prate[];
extern int sfmpv_conv_29_97[], sfmpv_conv_59_94[];
void sfmpv_NextTc(SfdTimeCode *src, int rate, int drop, SfdTimeCode *dst);

/* Says whether a picture's time code is out of order: it must come after the last decoded picture's, and by no more
   than a set number of seconds. Out: 1 when it is wrong.
   Games: Both games.
   Versions: Japanese. */
int sfmpv_DetectTcErr(SfdPly *player, M2vPicAtr *pic) {
    SfdTimeCode tc;
    int now;
    int rate;
    int start;
    int span;

    if (player->tim.best.valid == 0) {
        return 0;
    }
    Sofdec_repack_timecode_words((int *)pic, (int *)&tc);
    SFTIM_Tc2Time(&tc, &now, &rate);
    SFTIM_Tc2Time(&player->tim.best.tc, &start, &rate);
    span = SFSET_GetCond(player, 53) * rate;
    if (now <= start) {
        return 1;
    }
    if (now < start + span) {
        return 0;
    }
    return 1;
}

/* Gives a picture a rebuilt time code: from its time stamp when it has one; otherwise the one after the last decoded
   picture's; or, for a picture that shares that one's place, the same one. A first picture with nothing to go on
   starts from zero.
   Games: Both games.
   Versions: Japanese. */
void sfmpv_DoReformTc(SfdPly *player, M2vPicAtr *pic, long long pts, int flag) {
    int rate = pic->frame_rate_code;
    int tmpref = pic->temporal_reference;
    int drop = pic->drop_frame_flag;
    SfdTimeCode *last = &player->tim.best.tc;
    int *valid = &player->tim.best.valid;
    SfdTimeCode tc;

    if (flag != 0 && pts >= 0) {
        sfmpv_Pts2Tc(pts, rate, drop, tmpref, &tc);
        pic->time_code_hours = tc.hour;
        pic->time_code_minutes = tc.minute;
        pic->time_code_seconds = tc.second;
        pic->time_code_pictures = tc.frame;
    } else if (*valid == 0) {
        if (player->see.rec == 0) {
            pic->drop_frame_flag = 0;
            pic->time_code_hours = 0;
            pic->time_code_minutes = 0;
            pic->time_code_seconds = 0;
            pic->time_code_pictures = 0;
        }
    } else if (flag != 0) {
        sfmpv_NextTc(last, rate, drop, &tc);
        pic->time_code_hours = tc.hour;
        pic->time_code_minutes = tc.minute;
        pic->time_code_seconds = tc.second;
        pic->time_code_pictures = tc.frame;
    } else {
        pic->time_code_hours = last->hour;
        pic->time_code_minutes = last->minute;
        pic->time_code_seconds = last->second;
        pic->time_code_pictures = last->frame;
        pic->temporal_reference = tmpref + (last->add - tmpref + 0x337) / 1024 * 1024;
    }
}

/* Turns a time stamp into a time code (hours, minutes, seconds and picture number, as stored in the picture track).
   Two picture rates used in American and Japanese television (29.97 and 59.94 a second) use "drop-frame" counting,
   where some picture numbers are left out each minute so the code keeps up with the clock; a table handles those.
   Games: Both games.
   Versions: Japanese. */
void sfmpv_Pts2Tc(int pts, int prate, int drop, int tmpref, SfdTimeCode *tc) {
    int rate = SFTIM_prate[prate];
    int rnd = sfmpv_fps_round[prate];
    int *tbl;
    int fno;
    int hour;
    int ten;
    int min;
    int sec;
    int frm;
    int sec_tot;
    int min_tot;

    fno = UTY_MulDivRound(pts, rate, 22500000) - tmpref;
    fno = (fno < 0) ? 0 : fno;
    if (drop != 0 && (rate == 29970 || rate == 59940)) {
        tbl = (rate == 29970) ? sfmpv_conv_29_97 : sfmpv_conv_59_94;
        hour = fno / tbl[0];
        fno = fno % tbl[0];
        ten = fno / tbl[1];
        fno = fno % tbl[1];
        if (fno < tbl[2]) {
            min = 0;
            sec = fno / tbl[5];
            frm = fno % tbl[5];
        } else {
            fno -= tbl[2];
            min = fno / tbl[3] + 1;
            fno = fno % tbl[3];
            if (fno < tbl[4]) {
                sec = 0;
                frm = fno + tbl[7];
            } else {
                fno -= tbl[4];
                sec = fno / tbl[5] + 1;
                frm = fno % tbl[5];
            }
        }
        min += tbl[6] * ten;
    } else {
        sec_tot = fno / rnd;
        frm = fno % rnd;
        min_tot = sec_tot / 60;
        sec = sec_tot % 60;
        hour = min_tot / 60;
        min = min_tot % 60;
    }
    tc->hour = hour;
    tc->minute = min;
    tc->second = sec;
    tc->frame = frm;
}

/* Works out the time code of the picture after a given one, carrying into seconds, minutes and hours. In drop-frame
   counting, picture numbers 0 and 1 are left out at the start of every minute not divisible by ten.
   Games: Both games.
   Versions: Japanese. */
void sfmpv_NextTc(SfdTimeCode *src, int rate, int drop, SfdTimeCode *dst) {
    int round;
    int frame;
    int hour;
    int minute;
    int second;

    round = sfmpv_fps_round[rate];
    frame = src->frame + src->add + 1;
    hour = src->hour;
    minute = src->minute;
    second = src->second;
    second += frame / round;
    frame %= round;
    minute += second / 60;
    second %= 60;
    hour += minute / 60;
    minute %= 60;
    if (drop != 0 && second == 0 && minute % 10 != 0 && (frame == 0 || frame == 1)) {
        frame = 2;
    }
    dst->hour = hour;
    dst->minute = minute;
    dst->second = second;
    dst->frame = frame;
}

/* Records the first picture's time code as the start of the track, once. Later times are counted from it.
   likely: sfmpv_SetHeadTtu (high; DW4's body, taking the time code from Sofdec_repack_timecode_words)
   Games: Both games.
   Versions: Japanese. */
void Sofdec_latch_first_timecode(SfdPly *player, M2vPicAtr *pic) {
    SfdTimeRec *state = &player->tim.state;
    SfdTimeCode tc;
    int time;
    int unit;

    if (state->valid != 0) {
        return;
    }
    Sofdec_repack_timecode_words((int *)pic, (int *)&tc);
    tc.add = 0;
    SFTIM_Tc2Time(&tc, &time, &unit);
    state->tc = tc;
    state->time = time;
    state->unit = unit;
    state->valid = 1;
}

/* Records the time of the picture just read, counted from the track's start, and keeps the latest such time seen.
   likely: sfmpv_SetDecTtu (high; DW4's body, taking the time code from Sofdec_repack_timecode_words)
   Games: Both games.
   Versions: Japanese. */
void Sofdec_publish_relative_timecode(SfdPly *player, M2vPicAtr *pic) {
    SfdTimeRec *state = &player->tim.state;
    SfdTimeRec *cur = &player->tim.cur;
    SfdTimeRec *best = &player->tim.best;
    SfdTimeCode tc;
    int time;
    int unit;

    Sofdec_repack_timecode_words((int *)pic, (int *)&tc);
    SFTIM_Tc2Time(&tc, &time, &unit);
    cur->tc = tc;
    cur->time = time - state->time;
    cur->valid = 1;
    cur->unit = unit;
    if (cur->time >= best->time) {
        *best = *cur;
    }
}

/* Frees the picture stage: puts its settings back as the library-wide ones (so a decoder being rebuilt gets them
   again), frees its pre-reader and its picture decoder. Out: 0, or an error.
   Games: Both games.
   Versions: Japanese. */
int SFMPV_Destroy(SfdPly *player)  {
    SfdMpv *mpv = player->trn[2].hn.mpv;
    void *dec = mpv->handle;
    if (dec == 0)
        return 0;
    sfmpv_para = mpv->cond;
    sfmpv_rfb_adr_tbl = mpv->work;
    sfmpv_ta_adr_tbl = mpv->bufs; /* Outbreak's keeps no picture user buffer */
    SFMPVP_Destroy(player);
    if (sfmpv_DestroySub(dec) != 0)
        return SFLIB_SetErr(player, 0xFF000F0C);
    mpv->handle = 0;
    return 0;
}

int sfmpv_DestroySub(void *handle);

/* Copies the seven values of a time code out of a picture's description, where they sit apart, into a compact
   record.
   Games: Both games.
   Versions: Japanese. */
void Sofdec_repack_timecode_words(int *src, int *dst) {
    dst[0] = src[4];
    dst[1] = src[7];
    dst[2] = src[8];
    dst[3] = src[9];
    dst[4] = src[10];
    dst[5] = src[11];
    dst[6] = src[5];
}

#ifdef NON_MATCHING   /* 3 words off: the loads of time and unit and the store of valid come in another order.
   nm-1b (2026-12-24), the second scheduling pass's dump: the loads of time and start->time have priority 5, the load
   of unit 4 (its store is a leaf); the game issues unit first, so in its RTL that load had a longer chain. Tried: an
   unsigned unit, `time -= start->time` before the stores, start declared in the block, start->time read through the
   player, time and unit declared the other way, each with six store orders (36 forms), -fno-strict-aliasing: all 3
   or worse.
   KNOWN GAP, PROVEN 2026-12-24 (fb-gaps): this C is right; the order depends on uninitialised memory inside ee-gcc
   2.96 (the alias-set field of the stack loads it builds again after register allocation: see mwPlyFxGetLumiPrm's
   note in mwsfsfx_scan3.c). This exact function repeated 300 times in one file gives the game's 66 words in 28 of
   the copies (File 2: 16 of 200); api-run/rewrite/scratch/fb-gaps/dice.py. Taken off the permuter farm.
   gap-check (2026-12-24): measured again, 28 of 300 copies exact in both games; 22 flag sets change nothing; and
   with the tree's 16 pieces of sfmpv.c joined into one file (113 functions) this function still comes out in
   our order, so the long file alone does not bring the game's order back. docs/KNOWN_GAPS.md. */
int sfmpv_IsDefect(SfdPly *player, int kind);
int sfmpv_IsPtypeSkip(SfdPly *player, unsigned int kind);

/* Records, once, how far the first picture to be shown lies from the track's start. The clock uses it so that the
   movie's time begins at zero.
   likely: sfmpv_SetStartTtu (medium; God Hand's body of that name does the same with other types)
   Games: Both games.
   Versions: Japanese. */
void Sofdec_latch_first_picture_offset(SfdPly *player) {
    SfdTimeRec *rec = &player->tim.vofst;
    SfdTimeRec *start = &player->tim.state;

    if (rec->valid == 0) {
        SfdTimeCode tc = player->tim.cur.tc;
        int time;
        int unit;

        if (sfmpv_IsDefect(player, 3) == 0) {
            if (sfmpv_IsPtypeSkip(player, 3) == 0) {
                tc.add = 0;
            }
        }
        SFTIM_Tc2Time(&tc, &time, &unit);
        rec->tc = tc;
        rec->time = time - start->time;
        rec->valid = 1;
        rec->unit = unit;
    }
}
#endif

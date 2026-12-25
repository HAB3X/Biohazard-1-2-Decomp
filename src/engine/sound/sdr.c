/* BOTH GAMES | engine > sound > sdr.c */
/* SDR: the main processor's side of the sound driver (Tamsoft's TSNDDRV.IRX), which plays every sound effect, voice and
   piece of music. Words used here:
     - the IOP is the PS2's second processor; it runs the sound driver and the disc. The main processor (the EE) asks
       it to do things by a remote call (SIF RPC) over one of two channels: TSNDDRV_DEV sends commands, TSNDGET_DEV
       reads the driver's state.
     - the command queue (sndque_tbl) is a ring of 32 slots: each Sdr... call (SdrSeReq, SdrAllStop, SdrDmaLoadReq...)
       writes one command into the next slot and answers -1 when that slot is still full. A slot is free while its
       first word is below 0. A command word is its command number (opcode) in the top byte and a 24-bit value.
     - each frame SdrSendReq packs the queued commands into one run of bytes (sbuff, ended by 0xFF; sending_req and
       the makebuff functions) and sends it in one call.
     - a semaphore is a lock: only one send, and one state question, may be under way at a time.
   The function names are Tamsoft's own: the driver's error messages print them.
   Games: Both games.
   Versions: Japanese. */
#include "kernel.h"
#include "sce.h"
#include "system.h"
#include "sound_bank_queue.h"
#include "src/engine/memory_cards/save_work.h"
#include "engine_sound_decls.h"
#include "engine_starting_up_decls.h"
#include "engine_sound_types.h"
#include "cpinet_sleep_decls.h"

typedef struct {
    u32 pkt_addr;
    u32 rpc_id;
    s32 sema_id;
    u32 mode;
    u32 command;
    void *buff;
    void *cbuff;
    void (*end_function)(void *);
    void *end_param;
    void *server;           /* 0x24: set once the IOP side answers */
} sceSifClientData;

s32 sceSifBindRpc(sceSifClientData *cd, u32 rpc_number, u32 mode);
s32 sceSifCallRpc(sceSifClientData *cd, u32 fno, u32 mode, void *send, s32 ssize, void *recv, s32 rsize,
                  void (*end_func)(void *), void *end_param);
/* wakes a thread from an interrupt handler */
s32 interrupt_wakeup_thread_or_defer_current_thread_candidate(s32 thread);

#define SDR_DEV 0x00000000       /* RPC ids of the two driver channels */
#define SDR_GET 0x00000001

extern sceSifClientData D_00292F40;   /* TSNDGET_DEV */
extern sceSifClientData ClientData;   /* TSNDDRV_DEV */

#ifdef VERSION_F2
#define SDR_WARN(...)             /* File 2 prints none of the driver's messages */
#else
#define SDR_WARN(...) printf(__VA_ARGS__)
#endif
void clear_sound_bank_queue(void);


/* Sound command queue: 32 slots, a slot is free while its first word is negative. A command word
   is (opcode << 24) | 24-bit argument. */

/* A sound effect request in the queue: opcode bits 0-2 say which of volume, pan and pitch are given. */
typedef struct {
    s32 id;
    s8 vol;             /* 0x04 */
    s8 pan;
    s16 pitch;          /* 0x06 */
    s8 flag;            /* 0x08 */
} SdrSeSlot;

s32 SdrSeReq(u32 key, s8 vol, s8 pan, s16 pitch, s8 flag);
s32 SdrSeChg(u32 key, s8 vol, s8 pan, s16 pitch);
extern u8 sbuff[0x200];
#define SLOT_U8(s, off) (((u8 *)(s))[off])
#define SLOT_U16(s, off) (*(u16 *)((u8 *)(s) + (off)))
s32 sending_req(SdrSlot *s);
s32 SdrGetStateSend(u32 cmd, s32 arg);

/* Empties the command queue: clears the read, write and send places and marks all 32 slots free. (Tamsoft's driver
   calls it sdr_initQue; the name comes from the game's own symbols.)
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x002141B0
void sdr_initQue(void) {
    s32 i = 31;

    sbuff_idx[0] = 0;
    sque_r_idx[0] = 0;
    sque_w_idx[0] = 0;
    do {
        sndque_tbl[i].id = -1;
        i--;
    } while (i >= 0);
}

/* SdrDelayThread's alarm: wakes the thread that is waiting there.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void wake_thread_on_alarm(s32 id, u16 time, void *thread) {
    interrupt_wakeup_thread_or_defer_current_thread_candidate((s32)thread);
    SYNC_EI();
}

/* SdrDelayThread: Sdr stands for sound driver.
   Waits `hsync` lines of the TV picture (horizontal blanks: about 15,700 a second) by sleeping until an alarm
   wakes it. Answers -2 when no alarm could be set.
   Name: from the game's own text ("SDR: SdrDelayThread: Error: SetAlarm").
   Games: Both games.
   Versions: Japanese. */
s32 SdrDelayThread(s32 hsync) {
    if (SetAlarm(hsync & 0xFFFF, wake_thread_on_alarm, (void *)GetThreadId()) < 0) {
        SDR_WARN(gSdrDelayThreadAlarmMsg);
        return -2;
    }
    return SleepThread();
}

/* Connects the remote call channel id to cd, trying again (a line's wait at a time) until the IOP's side of the sound
   driver is up. Answers 0 when connected, -1 when it fails.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00214210
s32 sdr_initDev(sceSifClientData *cd, u32 id) {
loop:
    if (sceSifBindRpc(cd, id, 0) < 0) {
        return -1;
    }
    if (cd->server == NULL) {
        if (SdrDelayThread(1) < 0) {
            return -1;
        }
        goto loop;
    }
    return 0;
}

/* Starts the sound driver: empties the queue, connects both channels and makes their two locks. Does nothing when it is
   already connected. Answers 0 when ready, -1 when a step fails (each failure has its message).
   Name: from the game's own text ("SDR: SdrInit: Error").
   Games: Both games.
   Versions: Japanese. */
s32 SdrInit(void) {
    struct SemaParam sp;
    s32 id;

    if (gSdrConnected != 0) {
        return 0;
    }
    sdr_initQue();
    if (sdr_initDev(&ClientData, SDR_DEV) < 0) {
        SDR_WARN(gSdrInitSendBindMsg);
        return -1;
    }
    if (sdr_initDev(&D_00292F40, SDR_GET) < 0) {
        SDR_WARN(gSdrInitGetBindMsg);
        return -1;
    }
    sp.initCount = 1;
    sp.maxCount = 1;
    sp.option = 0;
    if (gSdrCommandSema < 0) {
        if ((id = CreateSema(&sp)) <= 0) {
            SDR_WARN(gSdrInitSendSemaMsg);
            return -1;
        }
        gSdrCommandSema = id;
    }
    if (D_00239F1C < 0) {
        if ((id = CreateSema(&sp)) <= 0) {
            SDR_WARN(gSdrInitGetSemaMsg);
            return -1;
        }
        D_00239F1C = id;
    }
    gSdrConnected = 1;
    SDR_WARN(gSdrConnectedMsg, 2, 0);
    return 0;
}

/* cb_sifRpc: cb stands for callback, sif for processor link (SIF), Rpc for remote call (RPC).
   Runs when a remote call has finished: opens its lock again (the lock's number comes as the parameter).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
// src: MH1-SYM 0x00214CA0
void cb_sifRpc(void *sema) {
    iSignalSema((s32)sema);
}
#ifdef VERSION_F2   /* File 2 has it in not_sorted_yet/own1_f2.c */
void signal_semaphore_from_interrupt(void *sema);
#define cb_sifRpc signal_semaphore_from_interrupt
#endif

/* NOT USED BY FILE 2: its own is in libraries/unidentified/nh9_a_f2.c. */
/* Asks the driver for one of its state values (cmd); the answer arrives in D_00292FC0. Answers 0 when asked, -9 when
   the call fails.

   NOT USED BY FILE 2: its own is in libraries/unidentified/nh9_a_f2.c.
   Name: from the game's own text ("SDR: SdrGetStateSend: Error: Rpc").

   Games: File 1 only.
   Versions: Japanese. */
s32 SdrGetStateSend(u32 cmd, s32 arg) {
    WaitSema(D_00239F1C);
    D_00292FC0[0] = arg;
    if (sceSifCallRpc(&D_00292F40, cmd, 1, D_00292FC0, 16, D_00292FC0, 16, cb_sifRpc, (void *)D_00239F1C) < 0) {
        SDR_WARN(gSdrGetStateSendRpcMsg);
        SignalSema(D_00239F1C);
        return -9;
    }
    return 0;
}

/* Starts the sound driver at boot, asks for its state, turns the sound on and empties the sound bank load queue. Always
   1.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 init_sdr_audio_control(void) {
    SdrInit();
    SdrGetStateSend(0x10, 0);
    gSoundMuted = 0;
    clear_sound_bank_queue();
    return 1;
}

/* Starts the sound driver and the sound bank load queue (init_sdr_audio_control).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void init_engine_audio_and_banks(void) {
    init_sdr_audio_control();
}

/* Empties the sound bank load queue and points its buffer at the load area in the work memory.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void clear_sound_bank_queue(void) {
    memset(&gSoundBankQueue, 0, sizeof(gSoundBankQueue));
    if (gOptionsWorkMemory[0] != 0) {
        D_00295B48[0] = gOptionsWorkMemory[0] + 0x80000;
    }
}

/* Answers whether sound bank i has loaded: 0 when no load was ever queued for it (its sounds play at once), 1 when its
   load has finished, -1 while it is still loading.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 query_sound_bank_request_state(s32 i) {
    u8 *open = gSoundBankSlotUsed;
    u8 *rec = (u8 *)&gSoundBankQueue;

    if (open[i] == 0) {
        return 0;
    }
    /* match: a one-case switch; an if gives another branch layout */
    switch (rec[i + SOUND_BANK_SLOT_STATE_OFFSET]) {
    case 2:
        return 1;
    }
    return -1;
}

/* Closes the sound bank file being read (if one is open) and empties the load queue.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void close_sound_bank_loader(void) {
    u8 *p = (u8 *)&gSoundBankQueue;

    if (gSoundBankFileHandle[0] != 0) {
        ADXF_Close(*(ADXF *)(p + SOUND_BANK_FILE_OFFSET));
    }
    clear_sound_bank_queue();
}


/* The opcode of a sound effect request or change: bit 0 volume given, bit 1 pan, bit 2 pitch (each 1 or 0); a change
   also has bit 3. Capcom's macros, as Resident Evil Code: Veronica X's sound driver has them (recvx-decomp,
   include/ps2/veronica/prog/macros.h, MIT). */
#define CheckCmdReq(vol, pan, pitch) (0x00 | 0 | ((vol) & 1) | (((pan) & 1) << 1) | (((pitch) & 1) << 2))
#define CheckCmdChg(vol, pan, pitch) (0x00 | 8 | ((vol) & 1) | (((pan) & 1) << 1) | (((pitch) & 1) << 2))

#pragma push
#pragma optimization_level 4
/* SdrSeReq: Sdr stands for sound driver, Se for sound effect, Req for request.
   Queues a sound effect to play: key is bank << 16 | sound << 8 | a third byte. A volume, pan (left-right) or pitch
   below 0 uses the bank's own; flag is passed on. Answers 0 when queued, -1 when the queue is full.
   Name: from the game's own text ("SDR: SdrSeReq: Warning: sndque").

   match: -O4 is what the original was built with; the flags made with CheckCmdReq from `? 1 : 0` tests, as in Code:
   Veronica X's SdrSeReq (recvx-decomp src/ps2/veronica/prog/ps2_snddrv.c, MIT; Outbreak's adds the flag).

   Games: Both games.
   Versions: Japanese. */
// src: RECVX src/ps2/veronica/prog/ps2_snddrv.c SdrSeReq
s32 SdrSeReq(u32 key, s8 vol, s8 pan, s16 pitch, s8 flag) {
    s32 w = sque_w_idx[0];
    s8 op;

    if (sndque_tbl[w].id >= 0) {
        SDR_WARN(gSdrSeReqOverflowMsg);
        return -1;
    }
    /* The command number says which of volume, pan and pitch are given. */
    op = CheckCmdReq((vol >= 0) ? 1 : 0, (pan >= 0) ? 1 : 0, (pitch >= 0) ? 1 : 0);
    sndque_tbl[w].id = (op << 24) | (key & 0xFFFFFF);
    D_00292DC4[w].v = vol;
    D_00292DC5[w].v = pan;
    D_00292DC6[w].v = pitch;
    D_00292DC8[w].v = flag;
    sque_w_idx[0] = (sque_w_idx[0] + 1) % 32;
    return 0;
}
#pragma pop

/* Stops a sound effect: drops its requests still in the queue and queues a stop (command 8), unless a stop for it is
   already queued. Answers 0, or -1 when the queue is full.
   Name: from the game's own text ("SDR: SdrSeCancel: Warning: sndque").
   Games: Both games.
   Versions: Japanese. */
s32 SdrSeCancel(u32 key) {
    s32 i = sque_r_idx[0];
    u32 k = key & 0x7F7F7F;
    s32 w = sque_w_idx[0];
    SdrSlot *s;
    s32 id;

    /* Walk the queue: a stop already there ends it; each other command for this sound is blanked (0x7F). */
    while ((id = (s = &sndque_tbl[i])->id) >= 0) {
        if ((id & 0x7F7F7F) == k) {
            if ((id >> 24) == 8) {
                return 0;
            }
            s->id = 0x7F000000;
        }
        i = (i + 1) % 32;
        if (i == w) {
            break;
        }
    }
    /* Queue the stop. */
    s = &sndque_tbl[w];
    if (s->id >= 0) {
        SDR_WARN(gSdrSeCancelOverflowMsg);
        return -1;
    }
    w = sque_w_idx[0];
    s->id = (key & 0xFFFFFF) | 0x08000000;
    sque_w_idx[0] = (w + 1) % 32;
    return 0;
}

#pragma push
#pragma optimization_level 4
/* Queues a change to a playing sound's volume, pan or pitch (below 0: leave it as it is). Answers 1 when nothing is to
   change, 0 when queued, -1 when the queue is full.
   Name: from the game's own text ("SDR: SdrSeChg: Warning: sndque").

   match: -O4 as in SdrSeReq; CheckCmdChg and the slot reached by index each time, as in Code: Veronica X's SdrSeChg
   (recvx-decomp, MIT).

   Games: Both games.
   Versions: Japanese. */
// src: RECVX src/ps2/veronica/prog/ps2_snddrv.c SdrSeChg
s32 SdrSeChg(u32 key, s8 vol, s8 pan, s16 pitch) {
    s32 w = sque_w_idx[0];
    s8 op;

    if (sndque_tbl[w].id >= 0) {
        SDR_WARN(gSdrSeChgOverflowMsg);
        return -1;
    }
    op = CheckCmdChg((vol >= 0) ? 1 : 0, (pan >= 0) ? 1 : 0, (pitch >= 0) ? 1 : 0);
    if (op == (0 | 8)) {
        return 1;
    }
    sndque_tbl[w].id = (op << 24) | (key & 0xFFFFFF);
    D_00292DC4[w].v = vol;
    D_00292DC5[w].v = pan;
    D_00292DC6[w].v = pitch;
    D_00292DC8[w].v = 0;
    sque_w_idx[0] = (sque_w_idx[0] + 1) % 32;
    return 0;
}
#pragma pop

/* Queues a change of the loudness of all sound effects.
   Name: from the game's own text ("SDR: SdrSeMasterVol: Warning: sndque").
   Games: Both games.
   Versions: Japanese. */
s32 SdrSeMasterVol(u16 vol) {
    SdrSlot *s = &sndque_tbl[sque_w_idx[0]];

    if (s->id >= 0) {
        SDR_WARN(gSdrSeMasterVolOverflowMsg);
        return -1;
    }
    s->id = 0x29000000 | ((u32)(vol << 8) & 0xFFFFFF);
    sque_w_idx[0] = (sque_w_idx[0] + 1) % 32;
    return 0;
}

/* Queues a change of the loudness of channel ch.
   Name: from the game's own text ("SDR: SdrMasterVol: Warning: sndque").
   Games: Both games.
   Versions: Japanese. */
s32 SdrMasterVol(u8 ch, u16 vol) {
    SdrSlot *s = &sndque_tbl[sque_w_idx[0]];

    if (s->id >= 0) {
        SDR_WARN(gSdrMasterVolOverflowMsg);
        return -1;
    }
    s->id = 0x4C000000 | ((u32)((ch << 16) | vol) & 0xFFFFFF);
    sque_w_idx[0] = (sque_w_idx[0] + 1) % 32;
    return 0;
}

/* Queues a command that stops every sound.
   Name: from the game's own text ("SDR: SdrAllStop: Warning: sndque").
   Games: Both games.
   Versions: Japanese. */
s32 SdrAllStop(void) {
    SdrSlot *s = &sndque_tbl[sque_w_idx[0]];

    if (s->id >= 0) {
        SDR_WARN(gSdrAllStopOverflowMsg);
        return -1;
    }
    s->id = 0x40000000;
    sque_w_idx[0] = (sque_w_idx[0] + 1) % 32;
    return 0;
}

/* Queues a command that silences every sound (mute not 0) or lets them play again (0).
   Name: from the game's own text ("SDR: SdrAllMute: Warning: sndque").
   Games: Both games.
   Versions: Japanese. */
s32 SdrAllMute(s32 mute) {
    SdrSlot *s = &sndque_tbl[sque_w_idx[0]];

    if (s->id >= 0) {
        SDR_WARN(gSdrAllMuteOverflowMsg);
        return -1;
    }
    s->id = 0x41000000 | ((u32)((mute != 0) << 16) & 0xFFFFFF);
    sque_w_idx[0] = (sque_w_idx[0] + 1) % 32;
    return 0;
}

/* Queues the sound output: stereo (1) or mono (0).
   Name: from the game's own text ("SDR: SdrSetOutputMode: Warning: sndque").
   Games: Both games.
   Versions: Japanese. */
s32 SdrSetOutputMode(s32 stereo) {
    SdrSlot *s = &sndque_tbl[sque_w_idx[0]];

    if (s->id >= 0) {
        SDR_WARN(gSdrSetOutputModeOverflowMsg);
        return -1;
    }
    s->id = 0x42000000 | ((u32)((stereo != 0) << 16) & 0xFFFFFF);
    sque_w_idx[0] = (sque_w_idx[0] + 1) % 32;
    return 0;
}

/* Sending: each frame the queued commands are packed into a byte stream (sbuff, ended by 0xFF)
   and sent to the driver in one RPC. */

/* Packs a sound effect command into the send bytes: its 4-byte word, then only the parts its command number says are
   given (volume, pan, a 2-byte pitch), then its flag and the end mark. Answers -1 when the send bytes are full.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 pack_sdr_se_command_with_optional_fields(u32 cmd, s32 a, s32 b, s32 c, s32 d) {
    u32 op = cmd >> 24;
    s32 len;
    s32 hasA = op & 1;
    s32 hasB;
    s32 hasC;
    u8 *p;

    len = 4;

    /* Count the bytes it needs; refuse when they do not fit. */
    if (hasA) {
        len++;
    }
    hasB = op & 2;
    hasC = op & 4;
    if (hasB) {
        len++;
    }
    if (hasC) {
        len += 2;
    }
    if (sbuff_idx[0] + len >= 0x200) {
        return -1;
    }
    p = &sbuff[sbuff_idx[0]];
    /* The command word, then the given parts and the flag, then the end mark 0xFF. */
    p[0] = op;
    p[1] = cmd >> 16;
    p[2] = cmd >> 8;
    p[3] = cmd;
    p += 4;
    if (hasA) {
        *p++ = a;
    }
    if (hasB) {
        *p++ = b;
    }
    if (hasC) {
        p[0] = (c & 0xFFFF) >> 8;
        p[1] = c & 0xFFFF;
        p += 2;
    }
    p[0] = d;
    sbuff_idx[0] += len + 1;
    p[1] = 0xFF;
    return 0;
}

/* Packs command 0x35 into the send bytes: its 4-byte word and three more bytes, then the end mark. Answers -1 when the
   send bytes are full.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 pack_sdr_word_and_payload(SdrSlot *s) {
    s32 sh;
    s32 n;
    u32 w;

    if (sbuff_idx[0] + 8 >= 0x200) {
        return -1;
    }
    w = s->id;
    sh = 24;
    n = 4;
    do {
        sbuff[sbuff_idx[0]] = w >> sh;
        n--;
        sh -= 8;
        sbuff_idx[0]++;
    } while (n > 0);
    w = s->a;
    sh = 16;
    n = 3;
    do {
        sbuff[sbuff_idx[0]] = w >> sh;
        n--;
        sh -= 8;
        sbuff_idx[0]++;
    } while (n > 0);
    sbuff[sbuff_idx[0]] = 0xFF;
    return 0;
}

/* Packs a command of up to 8 bytes into the send bytes: up to 4 bytes of its word, then up to 4 more, then the end
   mark. Answers -1 when it is too long or does not fit.
   Name: from the game's own text ("SDR: snddrv.c: makebuff8: Error").
   Games: Both games.
   Versions: Japanese. */
s32 makebuff8(u32 cmd, s32 len, s32 b0, s32 b1, s32 b2, s32 b3) {
    s32 sh;
    s32 n;

    if (len > 8) {
        SDR_WARN(gSdrMakebuff8LengthMsg);
        return -1;
    }
    if (sbuff_idx[0] + len >= 0x200) {
        return -1;
    }
    for (sh = 24, n = 4; n > 0 && len > 0; sh -= 8, n--, len--) {
        sbuff[sbuff_idx[0]++] = cmd >> sh;
    }
    if (len-- > 0) {
        sbuff[sbuff_idx[0]++] = b0;
    }
    if (len-- > 0) {
        sbuff[sbuff_idx[0]++] = b1;
    }
    if (len-- > 0) {
        sbuff[sbuff_idx[0]++] = b2;
    }
    if (len-- > 0) {
        sbuff[sbuff_idx[0]++] = b3;
    }
    sbuff[sbuff_idx[0]] = 0xFF;
    return 0;
}

/* Packs the first len bytes (up to 4) of a command word into the send bytes, then the end mark. Answers -1 when it is
   too long or does not fit.
   Name: from the game's own text ("SDR: snddrv.c: makebuff: Error").
   Games: Both games.
   Versions: Japanese. */
s32 makebuff(u32 cmd, s32 len) {
    s32 sh;

    if (len > 4) {
        SDR_WARN(gSdrMakebuffLengthMsg);
        return -1;
    }
    if (sbuff_idx[0] + len >= 0x200) {
        return -1;
    }
    for (sh = 24; len > 0; len--) {
        sbuff[sbuff_idx[0]] = cmd >> sh;
        sh -= 8;
        sbuff_idx[0]++;
    }
    sbuff[sbuff_idx[0]] = 0xFF;
    return 0;
}

/* Packs the first len bytes of a command that goes on for total bytes, with no end mark yet (the caller adds the rest).
   Answers -1 when it is too long or does not fit.
   Name: from the game's own text ("SDR: snddrv.c: makebuff_ext: Error").
   Games: Both games.
   Versions: Japanese. */
s32 makebuff_ext(u32 cmd, s32 len, s32 total) {
    s32 sh;

    if (len >= total || len > 4) {
        SDR_WARN(gSdrMakebuffExtLengthMsg);
        return -1;
    }
    if (sbuff_idx[0] + total >= 0x200) {
        return -1;
    }
    for (sh = 24; len > 0; len--) {
        sbuff[sbuff_idx[0]] = cmd >> sh;
        sh -= 8;
        sbuff_idx[0]++;
    }
    return 0;
}

/* sending_req: req stands for request.
   Packs one queued command into the send bytes; its command number says how many bytes it takes. A blanked command
   (0x7F) or an empty slot packs nothing. Answers -1 for a command it does not know or when the bytes are full.
   Name: from the game's own text ("SDR: snddrv.c: sending_req: Error").

   match: the byte parameters of the two packers it calls are plain ints (as Monster Hunter's prototypes have them).
   With u8 parameters the compiler converts each argument as it goes, which puts the command in a0 before the slot's
   bytes are read and moves s out of a0.

   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00215320
s32 sending_req(SdrSlot *s) {
    s32 op;
    s32 grp;
    s32 cmd;

    cmd = s->id;
    op = cmd >> 24;

    if (op == 0x7F) {
        return 0;
    }
    if (op == -1) {
        return 0;
    }
    /* By the command's group (its number's top half), how many of its bytes are sent. */
    grp = op & 0xF0;
    switch (grp) {
    case 0x00:
        return pack_sdr_se_command_with_optional_fields(cmd, SLOT_U8(s, 4), SLOT_U8(s, 5), SLOT_U16(s, 6),
                                                        SLOT_U8(s, 8));
    case 0x20:
        if (op & 8) {
            if (op == 0x29) {
                return makebuff(cmd, 3);
            }
            return makebuff(cmd, 1);
        }
        if (op == 0x22 || op == 0x20 || op == 0x24 || op == 0x23) {
            return makebuff(cmd, 3);
        }
        return makebuff(cmd, 2);
    case 0x30:
    case 0x70:
        if (op == 0x38 || op == 0x30 || op == 0x71 || op == 0x73) {
            return makebuff(cmd, 2);
        }
        if (op == 0x31 || op == 0x37 || (u32)(op - 0x39) <= 2 || op == 0x72 || op == 0x75) {
            return makebuff(cmd, 3);
        }
        if (op == 0x3D || op == 0x36 || op == 0x74) {
            return makebuff(cmd, 4);
        }
        if (op == 0x77 || op == 0x3C || op == 0x3E) {
            return makebuff8(cmd, 5, SLOT_U8(s, 4), 0, 0, 0);
        }
        if (op == 0x3F) {
            return makebuff8(cmd, 7, SLOT_U8(s, 4), SLOT_U8(s, 5), SLOT_U8(s, 6), 0);
        }
        if (op == 0x35) {
            return pack_sdr_word_and_payload(s);
        }
        return makebuff(cmd, 1);
    case 0x40:
        if ((u32)(op - 0x47) <= 3 || op == 0x41 || op == 0x42) {
            return makebuff(cmd, 2);
        }
        if (op == 0x4B) {
            return makebuff(cmd, 3);
        }
        if (op == 0x45 || op == 0x4C) {
            return makebuff(cmd, 4);
        }
        if (op == 0x44) {
            return makebuff8(cmd, 6, SLOT_U8(s, 4), SLOT_U8(s, 5), 0, 0);
        }
        if (op == 0x4D || op == 0x4E) {
            return makebuff_ext(cmd, 3, 0x15);
        }
        if (op == 0x4F) {
            return makebuff8(s->a, 6, (cmd >> 8) & 0xFF, cmd & 0xFF, 0, 0);
        }
        return makebuff(cmd, 1);
    case 0x60:
    case 0x50:
        return makebuff(cmd, 2);
    default:
        SDR_WARN(gSdrUnknownCommandMsg);
        return -1;
    }
}

/* SdrSendReq: Sdr stands for sound driver, Req for request.
   Sends the queued commands to the driver, once a frame: packs every queued command, then sends the bytes in one remote
   call; the call's end opens the lock again. With nowait it gives up (-1) when the last send is still going; else it
   waits for it.
   Name: from the game's own text ("SDR: SdrSendReq: Error: Rpc").
   Games: Both games.
   Versions: Japanese. */
s32 SdrSendReq(s32 nowait) {
    s32 i;
    SdrSlot *s;
    s32 size;

    /* Take the lock: give up, or wait, while the last send is still going. */
    if (nowait != 0) {
        if (PollSema(gSdrCommandSema) < 0) {
            return -1;
        }
    } else {
        WaitSema(gSdrCommandSema);
    }
    i = sque_r_idx[0];
    /* Pack each queued command and free its slot (stop when the bytes are full). */
    while ((s = &sndque_tbl[i])->id >= 0) {
        if (sending_req(s) < 0) {
            SDR_WARN(gSdrSendReqBuffOverflowMsg);
            break;
        }
        s->id = -1;
        i = (i + 1) % 32;
    }
    sque_r_idx[0] = i;
    /* Send the bytes (in 16-byte steps); nothing to send: open the lock again. */
    if (sbuff_idx[0] != 0) {
        size = (sbuff_idx[0] + 16) & ~15;
        if (nowait != 0) {
            nowait = 1;
        }
        if (sceSifCallRpc(&ClientData, SDR_DEV, nowait, sbuff, size, sbuff, 0, cb_sifRpc,
                          (void *)gSdrCommandSema) < 0) {
            SDR_WARN(gSdrSendReqRpcMsg);
            SignalSema(gSdrCommandSema);
            return -1;
        }
        sbuff_idx[0] = 0;
    } else {
        SignalSema(gSdrCommandSema);
    }
    return 0;
}

/* Sends the queued sound commands to the driver (SdrSendReq).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: File 1 only.
   Versions: Japanese. */
s32 flSndControll(s32 nowait) {
    return SdrSendReq(nowait);
}

/* Queues a command that clears sound port `port`.
   Name: from the game's own text ("SDR: SdrPortClr: Warning: sndque").
   Games: Both games.
   Versions: Japanese. */
s32 SdrPortClr(s32 port) {
    SdrSlot *s = &sndque_tbl[sque_w_idx[0]];

    if (s->id >= 0) {
        SDR_WARN(gSdrPortClrOverflowMsg, s);
        return -1;
    }
    s->id = 0x4A000000 | ((u32)((port & 0xFF) << 16) & 0xFFFFFF);
    sque_w_idx[0] = (sque_w_idx[0] + 1) % 32;
    return 0;
}

/* A slot of the queue as command 0x4F uses it: the block's address in the place of the sound commands' bytes. */
typedef struct SdrDmaCmd {
    u32 id;
    u32 addr;
    u32 pad;
} SdrDmaCmd;

/* Queues the three blocks of a sound bank (command 0x4F each: its place in main memory and its size), which the driver
   then copies across itself. The queue's place is read once and written back at the end.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
// src: MH1-SYM 0x002145D0
void sdr_dmaadr_set(u32 a0, s32 n0, u32 a1, s32 n1, u32 a2, s32 n2) {
    s32 i = sque_w_idx[0];
    SdrDmaCmd *s;
    SdrDmaCmd *q = (SdrDmaCmd *)sndque_tbl;
    u32 cmd;

    n0 = (n0 + 15) & ~15;
    s = &q[i];
    /* match: the first command word is built in two steps (it keeps its own register); the other two in one */
    cmd = n0 >> 4;
    cmd = 0x4F000000 | (cmd & 0xFFFFFF);
    s->id = cmd;
    s->addr = a0 | (n0 >> 20);
    i = (i + 1) % 32;
    n1 = (n1 + 15) & ~15;
    s = &q[i];
    cmd = 0x4F000000 | ((u32)(n1 >> 4) & 0xFFFFFF);
    s->id = cmd;
    s->addr = a1 | (n1 >> 20);
    i = (i + 1) % 32;
    n2 = (n2 + 15) & ~15;
    s = &q[i];
    cmd = 0x4F000000 | ((u32)(n2 >> 4) & 0xFFFFFF);
    s->id = cmd;
    s->addr = a2 | (n2 >> 20);
    sque_w_idx[0] = (i + 1) % 32;
}

/* SdrDmaLoadReq: Sdr stands for sound driver, Dma for DMA copy, Req for request.
   Queues the load of sound bank `bank` from main memory: its header, its sound table and its sounds (each on a 16-byte
   boundary, under 2 MB). Answers 0 when queued, -1 when the queue lacks 4 free slots, -2 for a bank number over 0xFFF,
   -3 for a block not on a 16-byte boundary, -4 for one too large.
   Name: from the game's own text ("SDR: SdrDmaLoadReq: Error").
   Games: Both games.
   Versions: Japanese. */
s32 SdrDmaLoadReq(u32 bank, u32 a0, s32 n0, u32 a1, s32 n1, u32 a2, s32 n2) {
    s32 n;
    s32 i;

    /* Refuse a bad bank number, a block off a 16-byte boundary or one too large. */
    if (bank > 0xFFF) {
        SDR_WARN(gSdrDmaLoadBankMsg);
        return -2;
    }
    if ((a2 | (a0 | a1)) & 0xF) {
        SDR_WARN(gSdrDmaLoadAlignMsg);
        return -3;
    }
    if (n0 > 0x1FFFF0 || n1 > 0x1FFFF0 || n2 > 0x1FFFF0) {
        SDR_WARN(gSdrDmaLoadSizeMsg);
        return -4;
    }
    /* It needs 4 free slots in a row. */
    for (i = sque_w_idx[0], n = 4; n > 0; n--) {
        if (sndque_tbl[i].id >= 0) {
            SDR_WARN(gSdrDmaLoadOverflowMsg);
            return -1;
        }
        i = (i + 1) % 32;
    }
    /* Queue the load (0x4D with the bank), then its three blocks. */
    i = sque_w_idx[0];
    sndque_tbl[i].id = 0x4D000000 | ((u32)(bank << 8) & 0xFFFFFF);
    sque_w_idx[0] = (i + 1) % 32;
    sdr_dmaadr_set(a0, n0, a1, n1, a2, n2);
    return 0;
}

/* Answers whether the last send has finished: 0 when it has; with nowait, 1 when it has not (else it waits).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00214C50
s32 SdrChkSendReq(s32 nowait) {
    if (nowait != 0) {
        if (PollSema(gSdrCommandSema) < 0) {
            return 1;
        }
    } else {
        WaitSema(gSdrCommandSema);
    }
    SignalSema(gSdrCommandSema);
    return 0;
}

/* SdrGetStateReceive: Sdr stands for sound driver.
   Answers the state value SdrGetStateSend asked for, once it has come (with nowait, -1 when it has not yet).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00214D50
s32 SdrGetStateReceive(s32 nowait) {
    s32 v;

    if (nowait != 0) {
        if (PollSema(D_00239F1C) < 0) {
            return -1;
        }
    } else {
        WaitSema(D_00239F1C);
    }
    v = D_00292FC0[0];
    SignalSema(D_00239F1C);
    return v;
}

/* Asks the driver for state value cmd and waits for the answer.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00214DB0
s32 SdrGetState(u32 cmd, s32 arg) {
    s32 r = SdrGetStateSend(cmd, arg);

    if (r < 0) {
        return r;
    }
    return SdrGetStateReceive(0);
}

/* Queues the echo (reverb) settings of core 0 to 2 of the sound chip (the SPU2): the echo's kind (0 to 9), depth, delay
   and feedback. Answers -3 for a bad core, -2 for a bad kind, -1 when the queue is full.
   Name: from the game's own text ("SDR: SdrSetRev: Error").
   Games: Both games.
   Versions: Japanese. */
s32 SdrSetRev(u32 core, u32 mode, s16 depth, u8 delay, u8 feedback) {
    SdrSlot *s;

    if (core > 2) {
        SDR_WARN(gSdrSetRevCoreMsg);
        return -3;
    }
    if (mode >= 10) {
        SDR_WARN(gSdrSetRevModeMsg);
        return -2;
    }
    s = &sndque_tbl[sque_w_idx[0]];
    if (s->id >= 0) {
        SDR_WARN(gSdrSetRevOverflowMsg);
        return -1;
    }
    mode |= (core + 1) << 6;
    s->id = 0x44000000 | ((u32)((mode << 16) | (depth & 0xFFFF)) & 0xFFFFFF);
    ((u8 *)&s->a)[0] = delay;
    ((u8 *)&s->a)[1] = feedback;
    sque_w_idx[0] = (sque_w_idx[0] + 1) % 32;
    return 0;
}

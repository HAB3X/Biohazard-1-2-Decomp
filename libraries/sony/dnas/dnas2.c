// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > dnas > dnas2.c */
/* Source: decompiled for this project from the game's code; no donor.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
/* netdnas: the DNAS library's state machine, its threads and its first entry point (File 2: netdnas too). */

#include "dnas2.h"

#ifdef VERSION_F2
/* File 2's symbol lists name these routines D_<File 1 address>. */
#define func_006C1100 D_006C1100
#define func_006C34A0 D_006C34A0
#define func_006C59B8 D_006C59B8
#define func_006C7778 D_006C7778
#endif

extern char _gp[];
extern DnasStatus D_00754830; /* _sce_dnas2_symbol110.status */
void func_006C34A0(u8 *buf);
s32 func_0072E218(void);
s32 func_00732FA8(const char *img);
s32 func_006C1100(void *arg0, void *arg1, void *arg2, void *arg3, s32 arg4, s32 arg5, void *arg6);
s32 _sce_dnas2_symbol15(s32 state, s32 error, s32 data);
s32 _sce_dnas2_symbol20(void);
s32 _sce_dnas2_symbol19(void);
s32 _sce_dnas2_symbol22(void);
s32 _sce_dnas2_symbol12(void);
s32 sceNetGlueThreadInit(s32 id);
s32 sceDNAS2Abort(void);
s32 func_006C59B8(s32 arg0, s32 arg1, s32 arg2);
s32 func_006C7778(s32 arg0, s32 arg1, s32 arg2);
void dnas2_EndCancelledRequest(void);
s32 func_006C05A8(s32 arg0);
s32 func_006C0698(s32 arg0);
s32 dnas2_IsShutdownAsked(void);
s32 dnas2_IsCancelAsked(void);

/* Builds the detail number of a disc check error, which the game can read in the status: the failed step in the top
   byte (`step` times 16,777,216), and below it parts of three bytes the library keeps in its state record (still
   named by their places, unk10684 to unk10686; what they hold is not known yet; the worker sets them to 1, 2 and 1
   for one answer of the server): the first byte times 256, the second times 16 (both kept within 0x3F0), the third
   times 4. In: `step`, 1 to 4. Out: the detail number.
   match: (kept this way to rebuild the original exactly) the three single-byte copies and this order of the parts.
   Name: worked out from what it does. _sce_dnas2_symbol15 calls it to fill in a failure's detail number.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
static inline u32 DnasErrSub(s32 step) {
    u8 a = _sce_dnas2_symbol110.unk10684;
    u8 b = _sce_dnas2_symbol110.unk10685;
    u8 c = _sce_dnas2_symbol110.unk10686;

    return (((b << 4) | (a << 8)) & 0x3F0) | ((step << 24) | (c << 2));
}

/* Ends the disc check request in progress and puts the library back to "waiting for a request". In: `arg0`, the result
   to report; `arg1`, not 0 when the request was cancelled. A cancelled request ends with -1 as its "how it ended";
   any other ends with the stage the worker was in.
   Name: worked out from what it does. The worker calls it when a request finishes or fails.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void dnas2_EndRequest(s32 arg0, s32 arg1) {
    u8 *p;
    u32 i;

    /* Step 1. Run the routine set for the end of a request (tidyUp). */
    _sce_dnas2_symbol110.tidyUp();
    /* Step 2. Wipe 32 bytes of working data, so nothing secret is left in memory.
       match: (for programmers) through `p`; indexing the member directly compiles to a different loop. */
    p = _sce_dnas2_symbol110.secretWork;
    for (i = 0; i < 0x20; i++) {
        p[i] = 0;
    }
    /* Step 3. Wait on idleSema (a semaphore: a counted wake-up signal, given each time the worker reaches stage 0),
       then go back to stage 0, recording how the request ended. */
    WaitSema(_sce_dnas2_symbol110.idleSema);
    _sce_dnas2_symbol15(0, arg1 ? -1 : _sce_dnas2_symbol110.stage, arg0);
}

/* Ends a disc check request that the game cancelled: back to "waiting for a request", with the "cancel" mark cleared.
   Name: worked out from what it does. The worker calls it when it finds the cancel mark.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void dnas2_EndCancelledRequest(void) {
    /* End the request as cancelled. */
    dnas2_EndRequest(0, 1);
    /* Clear a "carry on" wake-up the game may have sent, then clear the cancel mark under the lock. */
    PollSema(_sce_dnas2_symbol110.resumeSema);
    WaitSema(_sce_dnas2_symbol110.statusSema);
    _sce_dnas2_symbol110.cancelAsked = 0;
    SignalSema(_sce_dnas2_symbol110.statusSema);
}

/* Moves the disc check's worker from one stage to the next, and fills in the status the game can read. The check runs
   as a fixed sequence of stages; a move is only allowed from the stage that comes before. (Sony hid this library's
   real names; "_sce_dnas2_symbol15" is the label it carries.)
   In: `state`, the stage to move to; `error`, for a move back to stage 0, how the request ended; `data`, a detail for
   the status. Out: 0 when moved, -1 when the move is not allowed from the present stage.
   Name: Sony's hidden label, from Monster Hunter's symbol list. The worker calls it for every change of stage.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 _sce_dnas2_symbol15(s32 state, s32 error, s32 data) {
    /* The status record the game reads. match: (kept this way to rebuild the original exactly) it is reached by its
       own address name, D_00754830, not as _sce_dnas2_symbol110.status: the build tool finds this function's table
       of jumps (the list of places a multi-way choice goes to) from data addresses the C does not name. */
    DnasStatus *status = &D_00754830;
    s32 ret = 0;
    s32 step;

    /* Take the lock on the status. */
    WaitSema(_sce_dnas2_symbol110.statusSema);
    /* Stage 0 is "waiting for a request". Moving there ends a request: a negative `error` is a cancel (status 2); 10
       is a server failure (status 6) and 11 a network failure (status 7); 4, 8, 7 and 13 give status 5 with a
       detail number that names the step. The worker also comes back from those four stages when a check finishes,
       so status 5 is not only a failure. Any other is refused. */
    switch (state) {
    case 0:
        if (error < 0) {
            status->code = 2;
            status->subCode = 0;
        } else if (error == 10 || error == 11) {
            if (error == 10) {
                status->code = 6;
            } else if (error == 11) {
                status->code = 7;
            }
            status->subCode = data;
        } else {
            switch (error) {
            case 4:
                status->code = 5;
                step = 1;
                break;
            case 8:
                status->code = 5;
                step = 2;
                break;
            case 7:
                status->code = 5;
                step = 3;
                break;
            case 13:
                status->code = 5;
                step = 4;
                break;
            default:
                ret = -1;
                goto end;
            }
            status->subCode = DnasErrSub(step);
        }
        status->progress = 0;
        break;
    /* Each later stage checks that the worker is in the stage allowed before it, and notes progress for the game to
       read. Stage 5 may come from stage 4, or from stage 7 (then the status says 8, with step 3's detail). */
    case 1:
        if (_sce_dnas2_symbol110.stage != 0) {
            ret = -1;
            goto end;
        }
        break;
    case 2:
        if (_sce_dnas2_symbol110.stage != 1) {
            ret = -1;
            goto end;
        }
        break;
    case 3:
        if (_sce_dnas2_symbol110.stage != 2) {
            ret = -1;
            goto end;
        }
        status->progress = _sce_dnas2_symbol110.stage;
        break;
    case 4:
        if (_sce_dnas2_symbol110.stage != 3) {
            ret = -1;
            goto end;
        }
        break;
    case 5:
        switch (_sce_dnas2_symbol110.stage) {
        case 4:
            status->progress = 3;
            break;
        case 7:
            status->code = 8;
            status->progress = _sce_dnas2_symbol110.stage;
            status->subCode = DnasErrSub(3);
            break;
        default:
            ret = -1;
            goto end;
        }
        break;
    case 7:
        if (_sce_dnas2_symbol110.stage != 5) {
            ret = -1;
            goto end;
        }
        status->progress = _sce_dnas2_symbol110.stage;
        break;
    case 12:
        if (_sce_dnas2_symbol110.stage != 4) {
            ret = -1;
            goto end;
        }
        status->progress = 3;
        break;
    case 13:
        if (_sce_dnas2_symbol110.stage != 12) {
            ret = -1;
            goto end;
        }
        status->progress = 8;
        break;
    case 6:
        if (_sce_dnas2_symbol110.stage != 4) {
            ret = -1;
            goto end;
        }
        status->progress = 3;
        break;
    case 8:
        if (_sce_dnas2_symbol110.stage != 6) {
            ret = -1;
            goto end;
        }
        status->progress = 4;
        break;
    }
    /* The move is allowed: record the new stage. */
    _sce_dnas2_symbol110.stage = state;
/* Let go of the lock. */
end:
    SignalSema(_sce_dnas2_symbol110.statusSema);
    return ret;
}

/* Says whether the disc check's worker is idle, waiting for a request. Out: 1 when it is.
   Name: Sony's hidden label, from Monster Hunter's symbol list. sceDNAS2Shutdown and the
   library's request calls use it.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 _sce_dnas2_symbol20(void) {
    return _sce_dnas2_symbol110.waitingToStart > 0;
}

/* Says whether the disc check's worker is paused in the middle of a request, waiting for the game to supply something.
   Out: 1 when it is.
   Name: Sony's hidden label, from Monster Hunter's symbol list. sceDNAS2Shutdown and sceDNAS2Abort use it.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 _sce_dnas2_symbol19(void) {
    return _sce_dnas2_symbol110.waitingToResume > 0;
}

/* Wakes the disc check's worker to start a new request. Out: 0.
   Name: Sony's hidden label, from Monster Hunter's symbol list. The library's request calls use it.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 _sce_dnas2_symbol22(void) {
    SignalSema(_sce_dnas2_symbol110.startSema);
    return 0;
}

/* Wakes the disc check's worker to carry on with a request it paused in. Out: 0.
   Name: Sony's hidden label, from Monster Hunter's symbol list. sceDNAS2Shutdown and the calls
   that resume a paused check use it.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 _sce_dnas2_symbol12(void) {
    SignalSema(_sce_dnas2_symbol110.resumeSema);
    return 0;
}

/* Fetches a 16-byte record from the library (through a routine still named by its address, func_006C34A0) and tests
   a number from 0 to 7 kept in its first two bytes: the 16-bit value divided by 2,048, keeping the last three bits
   (bits 11 to 13). The worker uses it to tell the kind of check under way (it tests for 1 to 5; what each kind is
   called is not known yet). Then it overwrites those two bytes with random ones so they do not linger in memory.
   In: `arg0`, the number to test for. Out: 1 when they are equal.
   Part of the disc check (DNAS, Sony's online check that the disc is genuine); dnas2_WorkerThread calls it while it
   works through a check with Sony's server.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_006C05A8(s32 arg0) {
    u8 buf[0x10];
    u8 *p;
    s32 ret;
    u32 i;

    func_006C34A0(buf);
    /* match: (kept this way to rebuild the original exactly) the wipe goes through `p`, not buf itself. */
    p = buf;
    ret = ((*(u16 *)buf >> 11) & 7) == arg0;
    for (i = 0; i < 2; i++) {
        p[i] = DNAS_RANDOM_BYTE();
    }
    return ret;
}

/* Fetches the same 16-byte record and tests a second number from 0 to 7 in its first two bytes: the 16-bit value
   divided by 256, keeping the last three bits (bits 8 to 10). The worker tests it for 2 before it sends the game's
   data. The two bytes are then overwritten with random ones. In: `arg0`, the number to test for. Out: 1 when they
   are equal.
   Part of the disc check (DNAS, Sony's online check that the disc is genuine); dnas2_WorkerThread calls it while it
   works through a check with Sony's server.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_006C0698(s32 arg0) {
    u8 buf[0x10];
    u8 *p;
    s32 ret;
    u32 i;

    func_006C34A0(buf);
    /* match: (kept this way to rebuild the original exactly) the wipe goes through `p`, not buf itself. */
    p = buf;
    ret = ((*(u16 *)buf >> 8) & 7) == arg0;
    for (i = 0; i < 2; i++) {
        p[i] = DNAS_RANDOM_BYTE();
    }
    return ret;
}

/* Says whether the disc check library has been asked to shut down. Out: 1 when it has.
   Name: worked out from what it does. The worker checks it between stages.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 dnas2_IsShutdownAsked(void) {
    return _sce_dnas2_symbol110.shutdownAsked > 0;
}

/* Says whether the game has asked to cancel the disc check in progress. Out: 1 when it has.
   Name: worked out from what it does. The worker checks it between stages.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 dnas2_IsCancelAsked(void) {
    return _sce_dnas2_symbol110.cancelAsked > 0;
}

/* The whole life of the cancel helper job (a job: a task that runs beside the game's main one). Each time it is woken
   (abortSema), it marks the request as cancelled from outside and cancels it. It never returns in normal use.
   Out: 0 when the network part of the system would not take the job on.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 dnas2_AbortThread(void) {
    /* Join the network part of the system, or give up. */
    if (sceNetGlueThreadInit(GetThreadId()) < 0) {
        return 0;
    }
    /* Each wake-up: mark the cancel under the lock, then cancel. */
    for (;;) {
        WaitSema(_sce_dnas2_symbol110.abortSema);
        WaitSema(_sce_dnas2_symbol110.statusSema);
        _sce_dnas2_symbol110.abortedFromOutside = 1;
        SignalSema(_sce_dnas2_symbol110.statusSema);
        sceDNAS2Abort();
    }
}

/* The whole life of the disc check's worker job. The player sees its work as the "checking the disc" wait before the
   online lobby opens. It takes the check through its stages, each one a message sent to Sony's server or an answer
   read back, and stops when the library is shut down.
   Out: the result of shutting down, or a negative number when it could not start.
   Step map: (1) start the network pieces it needs; (2) loop on the current stage; (3) after each stage, note an
   outside cancel; (4) on any failure move to stage 10 (server failure) or 11 (network failure), where the next pass
   ends the request and goes back to stage 0; (5) on shut-down, tidy up.
   Result numbers used here: -601, the game cancelled; -603, the subCode of a cancel from outside; -107, a stage
   that could not move on; -110 and -109, the two special answers of stage 2.
   Two routines still named by their addresses do the talking: func_006C59B8 builds and sends message N to Sony's
   server, func_006C7778 reads and checks answer N. Two values the game supplied through the library's calls go
   with stages 6 and 12 (unk1068C from sceDNAS2AuthRecordData, unk10694 from func_006C1F38).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 dnas2_WorkerThread(void) {
    s32 ret;
    s32 result = 0;

    /* Step 1. Start three network pieces through the three start routines set in the state record (still named by
       their places: unk10710, unk1072C, unk10730), the second on port 443 (secure web). Any failure is reported to
       the job that started this one. */
    ret = _sce_dnas2_symbol110.unk10710();
    if (ret < 0) {
        _sce_dnas2_symbol110.startError = ret;
        SignalSema(_sce_dnas2_symbol110.readySema);
        return ret;
    }
    ret = _sce_dnas2_symbol110.unk1072C(&_sce_dnas2_symbol110, 443);
    if (ret < 0) {
        _sce_dnas2_symbol110.startError = ret;
        SignalSema(_sce_dnas2_symbol110.readySema);
        return ret;
    }
    ret = _sce_dnas2_symbol110.unk10730(1);
    if (ret < 0) {
        _sce_dnas2_symbol110.startError = ret;
        SignalSema(_sce_dnas2_symbol110.readySema);
        return ret;
    }
    _sce_dnas2_symbol110.workerStarted = 1;
    /* Step 2. Do whatever the current stage calls for. */
    for (;;) {
        switch (_sce_dnas2_symbol110.stage) {
        /* Stage 0, idle: tell everyone the worker is waiting, sleep until a request arrives, then move to stage 1. A
           shut-down or a cancel is handled here first. */
        case 0:
            WaitSema(_sce_dnas2_symbol110.statusSema);
            _sce_dnas2_symbol110.waitingToStart++;
            SignalSema(_sce_dnas2_symbol110.statusSema);
            SignalSema(_sce_dnas2_symbol110.idleSema);
            SignalSema(_sce_dnas2_symbol110.readySema);
            WaitSema(_sce_dnas2_symbol110.startSema);
            WaitSema(_sce_dnas2_symbol110.statusSema);
            _sce_dnas2_symbol110.waitingToStart--;
            SignalSema(_sce_dnas2_symbol110.statusSema);
            if (dnas2_IsShutdownAsked() > 0) {
                goto shutdown;
            }
            if (dnas2_IsCancelAsked() > 0) {
                dnas2_EndCancelledRequest();
                break;
            }
            if (_sce_dnas2_symbol15(1, 0, 0) < 0) {
                goto stateError;
            }
            break;
        /* Stage 1: send the first message to the server. */
        case 1:
            /* Clear the mark a cancel from outside left in the status. */
            if (_sce_dnas2_symbol110.status.subCode == -603) {
                WaitSema(_sce_dnas2_symbol110.statusSema);
                _sce_dnas2_symbol110.status.subCode = 0;
                SignalSema(_sce_dnas2_symbol110.statusSema);
            }
            result = func_006C59B8(0, 0, 0);
            if (dnas2_IsCancelAsked() > 0) {
                result = -601;
                dnas2_EndCancelledRequest();
                break;
            }
            if (result < 0) {
                goto failed;
            }
            if (_sce_dnas2_symbol15(2, 0, 0) < 0) {
                goto stateError;
            }
            break;
        /* Stage 2: read the first answer. Two special results either end the request with an error or start it again;
           otherwise move to stage 3. */
        case 2:
            result = func_006C7778(5, 0, 0);
            if (dnas2_IsCancelAsked() > 0) {
                result = -601;
                dnas2_EndCancelledRequest();
                break;
            }
            if (result == -110) {
                if (_sce_dnas2_symbol15(0, 4, 0) < 0) {
                    goto stateError;
                }
                /* Set the three bytes DnasErrSub reads (1, 2, 1) and, for step 1, the sub code they make. */
                _sce_dnas2_symbol110.unk10684 = _sce_dnas2_symbol110.unk10686 = 1;
                _sce_dnas2_symbol110.unk10685 = 2;
                _sce_dnas2_symbol110.status.subCode = 0x1000124;
            } else if (result == -109) {
                _sce_dnas2_symbol110.stage = 0;
                _sce_dnas2_symbol110.netMode = 0;
                if (_sce_dnas2_symbol15(1, 0, 0) < 0) {
                    goto stateError;
                }
            } else {
                if (result < 0) {
                    goto failed;
                }
                if (_sce_dnas2_symbol15(3, 0, 0) < 0) {
                    goto stateError;
                }
            }
            break;
        /* Stage 3: send the second message, in one of two forms depending on the kind of check. */
        case 3:
            if (func_006C05A8(2) == 0 && func_006C05A8(3) == 0) {
                result = func_006C59B8(1, 0, 0);
                if (dnas2_IsCancelAsked() > 0) {
                    result = -601;
                    dnas2_EndCancelledRequest();
                    break;
                }
                if (result < 0) {
                    goto failed;
                }
            } else {
                result = func_006C59B8(1, 0, _sce_dnas2_symbol110.lastPiece);
                if (dnas2_IsCancelAsked() > 0) {
                    result = -601;
                    dnas2_EndCancelledRequest();
                    break;
                }
                if (result < 0) {
                    goto failed;
                }
            }
            if (_sce_dnas2_symbol15(4, 0, 0) < 0) {
                goto stateError;
            }
            break;
        /* Stage 4: read the second answer. The answer's kind then decides: finished, or one of three further exchanges
           (stages 5, 12 or 6). */
        case 4:
            if (func_006C05A8(2) == 0 && func_006C05A8(3) == 0) {
                result = func_006C7778(6, 0, 0);
                if (dnas2_IsCancelAsked() > 0) {
                    result = -601;
                    dnas2_EndCancelledRequest();
                    break;
                }
                if (result < 0) {
                    goto failed;
                }
            } else {
                result = func_006C7778(6, 0, 1);
                if (dnas2_IsCancelAsked() > 0) {
                    result = -601;
                    dnas2_EndCancelledRequest();
                    break;
                }
                if (result < 0) {
                    goto failed;
                }
            }
            /* match: a call in each arm; with the state in a variable and one call the first two branches differ */
            if (func_006C05A8(2) > 0 || func_006C05A8(3) > 0) {
                dnas2_EndRequest(0, 0);
            } else if (func_006C05A8(4) > 0) {
                if (_sce_dnas2_symbol15(5, 0, 0) < 0) {
                    goto stateError;
                }
            } else if (func_006C05A8(1) > 0) {
                if (_sce_dnas2_symbol15(12, 0, 0) < 0) {
                    goto stateError;
                }
            } else if (func_006C05A8(5) > 0) {
                if (_sce_dnas2_symbol15(6, 0, 0) < 0) {
                    goto stateError;
                }
            }
            break;
        /* Stage 5: pause until the game supplies data, then send it and move to stage 7. */
        case 5:
            WaitSema(_sce_dnas2_symbol110.statusSema);
            _sce_dnas2_symbol110.waitingToResume++;
            SignalSema(_sce_dnas2_symbol110.statusSema);
            WaitSema(_sce_dnas2_symbol110.resumeSema);
            WaitSema(_sce_dnas2_symbol110.statusSema);
            _sce_dnas2_symbol110.waitingToResume--;
            SignalSema(_sce_dnas2_symbol110.statusSema);
            if (dnas2_IsShutdownAsked() > 0) {
                goto shutdown;
            }
            if (dnas2_IsCancelAsked() > 0) {
                dnas2_EndCancelledRequest();
                break;
            }
            if (func_006C0698(2) != 0) {
                result = func_006C59B8(3, (s32)_sce_dnas2_symbol110.downloadRecord, _sce_dnas2_symbol110.lastPiece);
                if (dnas2_IsCancelAsked() > 0) {
                    result = -601;
                    dnas2_EndCancelledRequest();
                    break;
                }
                if (result < 0) {
                    goto failed;
                }
                if (_sce_dnas2_symbol15(7, 0, 0) < 0) {
                    goto stateError;
                }
            }
            break;
        /* Stage 7: read the answer to that data. More to come: back to stage 5. Otherwise finished. */
        case 7:
            result = func_006C7778(7, (s32)_sce_dnas2_symbol110.downloadRecord, _sce_dnas2_symbol110.lastPiece);
            if (dnas2_IsCancelAsked() > 0) {
                result = -601;
                dnas2_EndCancelledRequest();
                break;
            }
            if (result < 0) {
                goto failed;
            }
            if (_sce_dnas2_symbol110.lastPiece > 0) {
                dnas2_EndRequest(0, 0);
            } else if (_sce_dnas2_symbol15(5, 0, 0) < 0) {
                goto stateError;
            }
            break;
        /* Stages 12 and 13: one more send and one more read, then finished. */
        case 12:
            result = func_006C59B8(8, _sce_dnas2_symbol110.unk10694, 1);
            if (dnas2_IsCancelAsked() > 0) {
                result = -601;
                dnas2_EndCancelledRequest();
                break;
            }
            if (result < 0) {
                goto failed;
            }
            if (_sce_dnas2_symbol15(13, 0, 0) < 0) {
                goto stateError;
            }
            break;
        case 13:
            result = func_006C7778(13, _sce_dnas2_symbol110.unk10694, 1);
            if (dnas2_IsCancelAsked() > 0) {
                result = -601;
                dnas2_EndCancelledRequest();
                break;
            }
            if (result < 0) {
                goto failed;
            }
            dnas2_EndRequest(0, 0);
            break;
        /* Stages 6 and 8: the same for the third kind of exchange. */
        case 6:
            result = func_006C59B8(2, _sce_dnas2_symbol110.unk1068C, 1);
            if (dnas2_IsCancelAsked() > 0) {
                result = -601;
                dnas2_EndCancelledRequest();
                break;
            }
            if (result < 0) {
                goto failed;
            }
            if (_sce_dnas2_symbol15(8, 0, 0) < 0) {
                goto stateError;
            }
            break;
        case 8:
            result = func_006C7778(12, _sce_dnas2_symbol110.unk1068C, 1);
            if (dnas2_IsCancelAsked() > 0) {
                result = -601;
                dnas2_EndCancelledRequest();
                break;
            }
            if (result < 0) {
                goto failed;
            }
            dnas2_EndRequest(0, 0);
            break;
        /* Stages 10 and 11, a failure: end the request with the error. */
        case 10:
        case 11:
            dnas2_EndRequest(result, 0);
            break;
        case 9:
            break;
        }
        /* Step 3. If the helper job cancelled the request from outside, show that in the status. */
        if (_sce_dnas2_symbol110.abortedFromOutside != 0) {
            WaitSema(_sce_dnas2_symbol110.statusSema);
            _sce_dnas2_symbol110.status.code = 7;
            _sce_dnas2_symbol110.status.subCode = -603;
            _sce_dnas2_symbol110.abortedFromOutside = 0;
            SignalSema(_sce_dnas2_symbol110.statusSema);
        }
        continue;
    /* Step 4. A stage that could not move on, or any failed send or read, lands here. The error's range decides
       between "network failure" (stage 11) and "server failure" (stage 10). */
    stateError:
        result = -107;
    failed:
        /* -699 to -600, or -99 and above: the network (stage 11); anything else: the server (stage 10). */
        if ((u32)(result + 699) < 100 || result >= -99) {
            _sce_dnas2_symbol15(11, 0, 0);
        } else {
            _sce_dnas2_symbol15(10, 0, 0);
        }
    }
/* Step 5. Shut-down: run the routine set for shutting down (netShutDown) and tell the job that asked. */
shutdown:
    ret = _sce_dnas2_symbol110.netShutDown();
    SignalSema(_sce_dnas2_symbol110.shutdownDoneSema);
    return ret;
}

/* Makes a job and starts it. The disc check library uses it for its worker. In: `entry`, the job's function; `stack`,
   `stackSize`, memory for it (bytes); `priority`, its turn order (a lower number runs first); `arg`, a value handed to
   the function. Out: the job's number, or the error from making or starting it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 dnas2_StartThread(void *entry, void *stack, s32 stackSize, s32 priority, void *arg) {
    DnasThreadParam param;
    s32 id;
    s32 ret;

    /* Describe the job and make it. */
    param.entry = entry;
    param.stack = stack;
    param.stackSize = stackSize;
    param.initPriority = priority;
    param.gpReg = _gp;
    id = CreateThread(&param);
    if (id <= 0) {
        return id;
    }
    /* Start it. If it will not start, delete it again. */
    ret = StartThread(id, arg);
    if (ret < 0) {
        DeleteThread(id);
        return ret;
    }
    return id;
}

/* Restarts the second processor (the IOP, the PlayStation 2's input/output chip) from a given file of system
   programs, through a routine still named by its address (func_00732FA8). In: `img`, the file.
   Part of the disc check (DNAS, Sony's online check that the disc is genuine). No call to it was found in the C or
   the disassembly yet.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void func_006C10E8(const char *img) {
    func_00732FA8(img);
}

/* Starts the disc check library on a console without a hard disk. (The disc check, "DNAS", is Sony's test that the
   game disc is genuine; the game must pass it before the online lobby opens.) In: five values passed on unchanged
   to the library's start routine (still named by its address), with 1 and 0 added for this no-hard-disk form; the
   game passes its title record, 48 (0x30) and three zeros. Out: 0 when started, or a negative error number.
   Name: Sony's, from Monster Hunter's symbol list. The game's disc check start-up calls it.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 sceDNAS2InitNoHDD(void *arg0, void *arg1, void *arg2, void *arg3, void *arg4) {
    return func_006C1100(arg0, arg1, arg2, arg3, 1, 0, arg4);
}

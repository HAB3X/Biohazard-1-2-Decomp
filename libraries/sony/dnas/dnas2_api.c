// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > dnas > dnas2_api.c */
/* netdnas: the DNAS library's public calls: the requests, shut down, abort, status and proxy (File 2: netdnas too).
   The original compiled them apart from dnas2.c: with the state getters defined in the same file the branches after
   their calls come out differently.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "dnas2.h"

#ifdef VERSION_F2
/* File 2's symbol lists name these routines D_<File 1 address>. */
#define func_006C9CE8 D_006C9CE8
#define func_0072A320 D_0072A320
#define func_0072B0C0 D_0072B0C0
#define func_0072B378 D_0072B378
#endif

DnasWork _sce_dnas2_symbol110 = {0};
extern DnasStatus D_00754830; /* _sce_dnas2_symbol110.status */

s32 _sce_dnas2_symbol20(void);
s32 _sce_dnas2_symbol19(void);
s32 _sce_dnas2_symbol22(void);
s32 _sce_dnas2_symbol12(void);
s32 sceNetGlueThreadTerminate(s32 id);
char *strncpy(char *dst, const char *src, u32 n);
s32 func_0072A320(void); /* match: the result is unused, but as void the first test uses another register */
s32 func_0072B0C0(void);
s32 func_0072B378(void);
s32 func_0072E218(void);
void func_006C9900(void);
void func_006C9CE8(s32 arg0);
u16 func_006C7B48(s32 arg0);

/* The checks every request starts with and the way it picks the connection mode. Both return from the caller.
   match: a note for programmers: the code is spelled this way because only this spelling rebuilds the game's exact
   machine code. macros; as static inline functions the code differs.
   match: a note for programmers: the code is spelled this way because only this spelling rebuilds the game's exact
   machine code. the requests write the context through `work` and read unk106B8 and statusSema from the context
   itself, which keeps its address in two registers as the original does. */
#define DNAS_CHECK_NET()                \
    ret = func_0072B0C0();              \
    if (ret > 0) {                      \
        ret = func_0072B378();          \
        if (ret < 0) {                  \
            return ret;                 \
        }                               \
        if (ret == 0) {                 \
            return -404;                \
        }                               \
    } else if (ret < 0) {               \
        return ret;                     \
    }

#define DNAS_SET_NET_MODE()                              \
    ret = func_0072B0C0();                               \
    if (ret > 0) {                                       \
        if (_sce_dnas2_symbol110.unk106B8 & 1) {         \
            work->unk10688_14 = 0;                       \
        } else {                                         \
            work->unk10688_14 = 2;                       \
        }                                                \
    } else if (ret == 0) {                               \
        work->unk10688_14 = 0;                           \
    } else {                                             \
        return ret;                                      \
    }

/* Asks the disc check's worker to start an "install" check and returns at once. sceDNAS2GetStatus reports how it goes.
   Out: 0 when the request was taken. -8 when the library is not started. -3 when the worker is busy. A network check
   may refuse it with another negative number.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 sceDNAS2AuthInstall(void) {
    DnasWork *work = &_sce_dnas2_symbol110;
    DnasStatus *status = &work->status;
    s32 ret;

    /* Step 1. The library must be started, the network up, and the worker idle. */
    if (D_0074412C == 0) {
        return -8;
    }
    DNAS_CHECK_NET();
    if (_sce_dnas2_symbol20() == 0) {
        return -3;
    }
    /* Step 2. Note which kind of check this is. */
    work->unk10688_11 = 2;
    work->unk10688_8 = 0;
    DNAS_SET_NET_MODE();
    work->unk106E0 = 1;
    /* Step 3. Set the status the game reads to "started", and wake the worker. */
    WaitSema(_sce_dnas2_symbol110.statusSema);
    status->code = 3;
    status->progress = 1;
    SignalSema(_sce_dnas2_symbol110.statusSema);
    _sce_dnas2_symbol22();
    return 0;
}

/* Asks the disc check's worker to start a check that also downloads a small piece of data from Sony's server, and
   returns at once. In: `arg0`, a record whose first number is the data's size, at most 65,535. Out: 0 when taken. -8
   library not started. -3 worker busy. -4 size too big.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 sceDNAS2AuthDataDownload(u32 *arg0) {
    DnasWork *work = &_sce_dnas2_symbol110;
    DnasStatus *status = &work->status;
    s32 ret;

    /* Step 1. The library must be started, the network up, the worker idle and the size in range. */
    if (D_0074412C == 0) {
        return -8;
    }
    DNAS_CHECK_NET();
    if (_sce_dnas2_symbol20() == 0) {
        return -3;
    }
    if (*arg0 > 0xFFFF) {
        return -4;
    }
    /* Step 2. Note which kind of check this is and where the data goes. */
    work->unk10688_11 = 4;
    work->unk10690 = arg0;
    work->unk10688_8 = 2;
    DNAS_SET_NET_MODE();
    work->unk106E0 = 1;
    /* Step 3. Set the status to "started", and wake the worker. */
    WaitSema(_sce_dnas2_symbol110.statusSema);
    status->code = 4;
    status->progress = 1;
    SignalSema(_sce_dnas2_symbol110.statusSema);
    _sce_dnas2_symbol22();
    _sce_dnas2_symbol12();
    return 0;
}

/* As sceDNAS2AuthDataDownload, but it can also be called while the worker is paused in the middle of a check, to hand
   it the next piece. In: `arg0`, the data record; `arg1`, whether this is the last piece. Out: 0 when taken. -8
   library not started. -3 worker neither idle nor paused. -4 size too big.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 sceDNAS2AuthDataDownload2(u32 *arg0, s32 arg1) {
    DnasWork *work = &_sce_dnas2_symbol110;
    DnasStatus *status = &work->status;
    s32 ret;

    if (D_0074412C == 0) {
        return -8;
    }
    DNAS_CHECK_NET();
    /* The worker is idle: start a new check. */
    if (_sce_dnas2_symbol20() > 0) {
        if (*arg0 > 0xFFFF) {
            return -4;
        }
        work->unk10688_11 = 4;
        work->unk10690 = arg0;
        work->unk10688_8 = 2;
        DNAS_SET_NET_MODE();
        work->unk106E0 = arg1;
        WaitSema(_sce_dnas2_symbol110.statusSema);
        status->code = 4;
        status->progress = 1;
        SignalSema(_sce_dnas2_symbol110.statusSema);
        _sce_dnas2_symbol22();
        _sce_dnas2_symbol12();
    /* The worker is paused in a check: give it this piece and let it carry on. */
    } else if (_sce_dnas2_symbol19() > 0) {
        if (*arg0 > 0xFFFF) {
            return -4;
        }
        work->unk10688_8 = 2;
        work->unk10690 = arg0;
        work->unk106E0 = arg1;
        WaitSema(_sce_dnas2_symbol110.statusSema);
        status->code = 4;
        status->progress = 3;
        SignalSema(_sce_dnas2_symbol110.statusSema);
        _sce_dnas2_symbol12();
    } else {
        return -3;
    }
    return 0;
}

/* Asks the disc check's worker to start its request of kind 9 with one value, and returns at once. What kind 9 checks
   is not shown here. In: `arg0`, the value. Out: 0 when taken. -8 library not started. -3 worker busy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_006C1F38(s32 arg0) {
    DnasWork *work = &_sce_dnas2_symbol110;
    DnasStatus *status = &work->status;
    s32 ret;

    /* Step 1. The library must be started, the network up, and the worker idle. */
    if (D_0074412C == 0) {
        return -8;
    }
    DNAS_CHECK_NET();
    if (_sce_dnas2_symbol20() == 0) {
        return -3;
    }
    /* Step 2. Note the kind of check and the value. */
    work->unk10688_11 = 1;
    work->unk10694 = arg0;
    work->unk10688_8 = 0;
    DNAS_SET_NET_MODE();
    work->unk106E0 = 1;
    /* Step 3. Set the status to "started", and wake the worker. */
    WaitSema(_sce_dnas2_symbol110.statusSema);
    status->code = 9;
    status->progress = 1;
    SignalSema(_sce_dnas2_symbol110.statusSema);
    _sce_dnas2_symbol22();
    _sce_dnas2_symbol12();
    return 0;
}

/* Shuts the disc check library down. The game calls it once the check is over. It stops the worker, deletes the
   library's jobs and locks, and overwrites all of its working memory with random bytes so nothing secret is left
   behind.
   Out: 0 when shut down (or not started). -3 when the worker is in the middle of something. Another number when a lock
   would not delete.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 sceDNAS2Shutdown(void) {
    u8 *p;
    u32 i;
    s32 ret;

    /* Step 1. Stop the network layer's timer. */
    func_0072A320();
    if (D_0074412C != 0) {
        if (_sce_dnas2_symbol110.shutdownAsked <= 0) {
            /* Step 2. Wait for the worker to be between stages. It must be idle or paused. */
            WaitSema(_sce_dnas2_symbol110.unk106D4);
            SignalSema(_sce_dnas2_symbol110.unk106D4);
            if (_sce_dnas2_symbol20() == 0) {
                return -3;
            }
            /* Step 3. Raise the "shut down" mark, wake the worker, and wait for it to say it has finished. */
            _sce_dnas2_symbol110.shutdownAsked = 1;
            if (_sce_dnas2_symbol20() > 0) {
                _sce_dnas2_symbol22();
            } else if (_sce_dnas2_symbol19() > 0) {
                _sce_dnas2_symbol12();
            }
            WaitSema(_sce_dnas2_symbol110.unk106CC);
            /* Step 4. Stop and delete the helper job, if there is one, and the worker. */
            if (_sce_dnas2_symbol110.unk410 != 0) {
                TerminateThread(_sce_dnas2_symbol110.unk41C);
                sceNetGlueThreadTerminate(_sce_dnas2_symbol110.unk41C);
                DeleteThread(_sce_dnas2_symbol110.unk41C);
                if (_sce_dnas2_symbol110.abortSema > 0) {
                    DeleteSema(_sce_dnas2_symbol110.abortSema);
                }
            }
            TerminateThread(_sce_dnas2_symbol110.unk418);
            DeleteThread(_sce_dnas2_symbol110.unk418);
            /* Step 5. Delete the seven locks. */
            ret = DeleteSema(_sce_dnas2_symbol110.unk106BC);
            if (ret != _sce_dnas2_symbol110.unk106BC) {
                return ret;
            }
            ret = DeleteSema(_sce_dnas2_symbol110.startSema);
            if (ret != _sce_dnas2_symbol110.startSema) {
                return ret;
            }
            ret = DeleteSema(_sce_dnas2_symbol110.resumeSema);
            if (ret != _sce_dnas2_symbol110.resumeSema) {
                return ret;
            }
            ret = DeleteSema(_sce_dnas2_symbol110.statusSema);
            if (ret != _sce_dnas2_symbol110.statusSema) {
                return ret;
            }
            ret = DeleteSema(_sce_dnas2_symbol110.unk106CC);
            if (ret != _sce_dnas2_symbol110.unk106CC) {
                return ret;
            }
            ret = DeleteSema(_sce_dnas2_symbol110.unk106D0);
            if (ret != _sce_dnas2_symbol110.unk106D0) {
                return ret;
            }
            ret = DeleteSema(_sce_dnas2_symbol110.unk106D4);
            if (ret != _sce_dnas2_symbol110.unk106D4) {
                return ret;
            }
            /* Step 6. Free the network work memory, overwrite the library's state with random bytes, and mark the
               library as not started. */
            if (_sce_dnas2_symbol110.unk420 != 0) {
                func_006C9CE8(_sce_dnas2_symbol110.unk420);
            }
            p = (u8 *)&_sce_dnas2_symbol110;
            for (i = 0; i < sizeof(DnasWork); i++) {
                p[i] = DNAS_RANDOM_BYTE();
            }
            func_006C9900();
            D_0074412C = 0;
        }
    }
    return 0;
}

/* Cancels the disc check in progress. The game calls it when the player backs out of the "checking" screen. Out: 0
   when the cancel was noted. -8 library not started. -6 when the worker could not be reached.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 sceDNAS2Abort(void) {
    DnasThreadParam info;
    s32 ret;

    if (D_0074412C == 0) {
        return -8;
    }
    /* The worker is idle or paused: check it is really asleep, then raise the "cancel" mark for it to find when it
       wakes. */
    if (_sce_dnas2_symbol20() > 0 || _sce_dnas2_symbol19() > 0) {
        ret = ReferThreadStatus(_sce_dnas2_symbol110.unk418, &info);
        if (ret < 0) {
            return ret;
        }
        if (info.status != 2) {
            return -6;
        }
        WaitSema(_sce_dnas2_symbol110.statusSema);
        _sce_dnas2_symbol110.cancelAsked = 1;
        SignalSema(_sce_dnas2_symbol110.statusSema);
    /* The worker is busy with the network: raise the mark, and break off the network call it is waiting in. */
    } else {
        WaitSema(_sce_dnas2_symbol110.statusSema);
        _sce_dnas2_symbol110.cancelAsked = 1;
        SignalSema(_sce_dnas2_symbol110.statusSema);
        if (PollSema(_sce_dnas2_symbol110.unk106D0) >= 0) {
            if (_sce_dnas2_symbol110.unk10728() < 0) {
                return -6;
            }
        }
    }
    return 0;
}

/* Gives the game the disc check's status: what it is doing, how far it has got, and any error. The game reads it every
   frame while the "checking" screen shows. In: `status`, where to put it. Out: 0, or -8 when the library is not
   started.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 sceDNAS2GetStatus(DnasStatus *status) {
    /* match: read in the declaration, and the source through a pointer set after the test */
    s32 unkC = status->unkC;
    u32 i;
    u8 *src;

    if (D_0074412C == 0) {
        return -8;
    }
    /* Copy the 16-byte status, keeping the caller's own last number. */
    src = (u8 *)&D_00754830;
    for (i = 0; i < 0x10; i++) {
        ((u8 *)status)[i] = src[i];
    }
    status->unkC = unkC;
    return 0;
}

/* Sets the proxy the disc check should go through to reach Sony's server, or clears it. (A proxy is a go-between
   computer some networks require.) In: `mode`, 1 to set, anything else to clear; `host`, its name; `port`. Out: 0. -8
   library not started. -5 name too long.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 sceDNAS2SetProxy(s32 mode, const char *host, u16 port) {
    if (D_0074412C == 0) {
        return -8;
    }
    if (mode == 1) {
        strncpy(_sce_dnas2_symbol110.unk204, host, 0x200);
        _sce_dnas2_symbol110.unk408 = port;
        if (_sce_dnas2_symbol110.unk204[0x1FF] != 0) {
            return -5;
        }
        _sce_dnas2_symbol110.unk404 = mode;
    } else {
        _sce_dnas2_symbol110.unk404 = 0;
    }
    return 0;
}

/* Reports the proxy the disc check is set to use. In: where to put the on/off mode, the name (up to `size` characters)
   and the port. Out: 0, or -8 when the library is not started.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 sceDNAS2GetProxy(s32 *mode, char *host, u32 size, u16 *port) {
    if (D_0074412C == 0) {
        return -8;
    }
    if (_sce_dnas2_symbol110.unk404 != 0) {
        *mode = _sce_dnas2_symbol110.unk404;
        strncpy(host, _sce_dnas2_symbol110.unk204, size);
        *port = _sce_dnas2_symbol110.unk408;
    } else {
        *mode = 0;
    }
    return 0;
}

/* Asks the disc check's worker to start a check of recorded data, and returns at once. In: `arg0`, the data. Out: 0
   when taken. -8 library not started. -3 worker busy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 sceDNAS2AuthRecordData(s32 arg0) {
    DnasWork *work = &_sce_dnas2_symbol110;
    DnasStatus *status = &work->status;
    s32 ret;

    /* Step 1. The library must be started, the network up, and the worker idle. */
    if (D_0074412C == 0) {
        return -8;
    }
    DNAS_CHECK_NET();
    if (_sce_dnas2_symbol20() == 0) {
        return -3;
    }
    /* Step 2. Note the kind of check and the data. */
    work->unk1068C = arg0;
    work->unk10688_11 = 5;
    work->unk10688_8 = 0;
    DNAS_SET_NET_MODE();
    work->unk106E0 = 1;
    /* Step 3. Set the status to "started", and wake the worker. */
    WaitSema(_sce_dnas2_symbol110.statusSema);
    status->code = 3;
    status->progress = 1;
    SignalSema(_sce_dnas2_symbol110.statusSema);
    _sce_dnas2_symbol22();
    _sce_dnas2_symbol12();
    return 0;
}

/* Asks the disc check's worker to start the check made before going online, and returns at once. This is the one the
   player waits on before the online lobby opens. Out: 0 when taken. -8 library not started. -3 worker busy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 sceDNAS2AuthNetStart(void) {
    DnasWork *work = &_sce_dnas2_symbol110;
    DnasStatus *status = &work->status;
    s32 ret;

    /* Step 1. The library must be started, the network up, and the worker idle. */
    if (D_0074412C == 0) {
        return -8;
    }
    DNAS_CHECK_NET();
    if (_sce_dnas2_symbol20() == 0) {
        return -3;
    }
    /* Step 2. Note the kind of check. */
    work->unk10688_11 = 3;
    work->unk10688_8 = 0;
    DNAS_SET_NET_MODE();
    work->unk106E0 = 1;
    /* Step 3. Set the status to "started", and wake the worker. */
    WaitSema(_sce_dnas2_symbol110.statusSema);
    status->code = 11;
    status->progress = 1;
    SignalSema(_sce_dnas2_symbol110.statusSema);
    _sce_dnas2_symbol22();
    return 0;
}

/* Writes two 16-bit numbers that func_006C7B48 gives for the values 2 and 5 into a message. In: `out`, where to write.
   Out: 4, the bytes written.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_006C29C8(u16 *out) {
    out[0] = func_006C7B48(2);
    out[1] = func_006C7B48(5);
    return 4;
}

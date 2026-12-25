/* FILE 1 JP/US ONLY | online > disc check > dnas_connect_f1.c */
/* NETDNAS.BIN (File 1): runs the DNAS check for the game, one step per call. DNAS is Sony's online disc check: before
   the game may go online (or install to the hard disk), Sony's server checks that the disc is a real one. The caller
   runs a step every frame and shows *progress (0 to 100 percent) while it waits. An older form of File 2's
   func_006AF0B0.

   Games: File 1 only.
   Versions: Japanese; not in the PAL release (it has no online play). */
#include "dnas2.h"
#include "collection_f2.h"
#include "online_connection_decls.h"
#include "online_disc_check_decls.h"
#include "online_disc_check_types.h"
#include "capcom/net_sockets.h"
#include "capcom/net_tcp.h"
#include "online_disc_check_f1_decls.h"
#include "dnas_connect_f1_decls.h"
#include "sony_dnas_decls.h"

int memcmp(const void *a, const void *b, u32 n);
u32 strlen(const char *s);
s32 sceDNAS2InitNoHDD(DnasInitArg *arg, s32 arg1, void *arg2, void *arg3, s32 arg4);

/* One step of the DNAS check (Sony's online check that the game disc is a real one, run before the game may go online
   or install to the hard disk; the player sees a "checking" window with a bar). Answers 1 when it passed, -1 once it
   has failed and cleaned up, 0 while it goes on. install 1 is the check before an install to the hard disk, 0 the one
   before going online. *time is the caller's wait count, only read here: once it passes 60 the check is stopped
   (aborted); the callers set it to 30 when the player holds Start to cancel. Each step sets *progress (0 to 100
   percent) for the bar. The online start (NetSetup_Dnas) and the install screen (ms_net_patch_set) run it every frame
   until it answers. Notes kept between calls: D_0023C240 is 1 for a special setup (below); D_0023C244 holds the DNAS
   library's last answer (the error code shown on a failure); D_0023C238 counts the calls of step 15. The special setup:
   a modem (device kind 2) while the pad data at gPadInputPorts' 0x08 reads 0x4300; what that value stands for is not
   known yet. It then turns off the usual name servers and uses a fixed one, 202.213.243.121.

   Step map: 0 start; 15 wait 60 calls (2 seconds, one a frame), moving the bar on; 16 and 17 wait for the disc drive; 1
   start the name lookup and the web code; 2 start Sony's DNAS library; 3 set the web proxy when the settings have one;
   4 ask the server (online or install); 10 wait for the answer; 90 an abort; 99 a failure; 98 and 101 put the name
   servers back; 100 shut the library down after a pass; 127 done.

   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 func_007437E0(s8 *step, s16 *time, s16 *progress, s8 install) {
    DnasInitArg arg;
    DnasStatus status;
    char *p;

    switch (*step) {
    case 0:
        /* Step 0: start: clear the notes, test for the special setup (see the opening) and turn off the network
           problem checks while the check runs. */
        D_0023C244 = 0;
        D_0023C240 = 0;
        if (*CurDevice == 2 && gPadInputPorts->unk8 == 0x4300) {
            D_0023C240 = 1;
        }
        if (D_0023C240 != 0) {
            CpInetDnsDispose();
        }
        CpInetInterfaceProblemEnable(0);
        *step = 15;
        *progress = 0;
        D_0023C238 = 0;
        break;
    case 15:
        /* Step 15: wait 60 calls (2 seconds at one a frame), the bar moving on one every 15. */
        if (D_0023C238 % 15 == 0) {
            (*progress)++;
        }
        if (D_0023C238++ >= 60) {
            D_0023C238 = 0;
            *step = 16;
        }
        break;
    case 16:
        /* Step 16: wait for the disc drive to stand by. */
        if (sceCdStandby() == 1) {
            *step = 17;
        }
        break;
    case 17:
        /* Step 17: wait for the drive's last command to finish. */
        if (sceCdSync(1) == 0) {
            *step = 1;
        }
        break;
    case 1:
        /* Step 1: the name lookup (special setup only) and, when going online, the web code; copy the library's 64 KB
           work data. */
        if (D_0023C240 != 0) {
            CpInetDnsInitialize(MyDomain, 0x79F3D5CA, 0); /* the name server 202.213.243.121 */
        }
        if (install == 0) {
            CpInetHttpResolvCacheInitialize();
            CpInetHttpInitialize();
        }
        sceCdDiskReady(0);
        memcpy(D_0080C840, D_00764CE0, 0x10000);
        (*step)++;
        *progress = 5;
        break;
    case 2:
        /* Step 2: start Sony's DNAS library with its work area (64 KB); 10 percent. */
        memset(D_0080C830, 0, 0x10);
        memset(&arg, 0, sizeof(arg));
        arg.unk0 = 1;
        arg.unkC = D_0080C840;
        arg.unk10 = 0x10000;
        arg.unk4 = D_0023B8F0;
        arg.unk8 = 8;
        D_0023C244 = sceDNAS2InitNoHDD(&arg, 0x30, 0, 0, 0);
        if (D_0023C244 < 0) {
            *step = 99;
            break;
        }
        (*step)++;
        *progress = 10;
        break;
    case 3:
        /* Step 3: the proxy from the settings ("host:port"), when one is set (bit 2 picks which); 20 percent. */
        if (D_0023C0B8 != 0) {
            /* Code note: the double cast is needed to rebuild the original's code. */
            if ((s8)(s32)D_0023C0B8 & 2) {
                strncpy(D_0080C730, D_0068B858, 0x100);
            } else {
                strncpy(D_0080C730, D_0068B967, 0x100);
            }
            p = D_0080C730 + strlen(D_0080C730) - 1;
            do {
                if (*p == ':') {
                    break;
                }
                p--;
            } while (D_0080C730 < p);
            if (D_0080C730 < p) {
                *p = 0;
                D_0023C244 = sceDNAS2SetProxy(1, D_0080C730, atoi(p + 1));
            }
        }
        if (D_0023C244 < 0) {
            *step = 99;
            break;
        }
        (*step)++;
        *progress = 20;
        break;
    case 4:
        /* Step 4: ask Sony's server: the online check or the install check; 30 percent. */
        if (install == 0) {
            D_0023C244 = sceDNAS2AuthNetStart();
        } else {
            D_0023C244 = sceDNAS2AuthInstall();
        }
        if (D_0023C244 < 0) {
            *step = 99;
            break;
        }
        *step = 10;
        *progress = 30;
        break;
    case 10:
        /* Step 10: wait for the answer: status 5 passed, 6 or 7 failed; each change moves the bar on 10 percent (to 80
           at most). Once the caller's wait count passes 60, stop the check. */
        memset(&status, 0, sizeof(status));
        D_0023C244 = sceDNAS2GetStatus(&status);
        if (D_0023C244 < 0) {
            *step = 99;
            break;
        }
        if (memcmp(D_0080C830, &status, sizeof(status)) != 0) {
            if (*progress < 80) {
                *progress += 10;
            }
            if (status.code == 5) {
                memcpy(D_0080C830, &status, sizeof(status));
                *step = 100;
                break;
            }
            if (status.code == 6 || status.code == 7) {
                D_0023C244 = status.subCode;
                *step = 99;
                break;
            }
        }
        memcpy(D_0080C830, &status, sizeof(status));
        if (*time > 60) {
            D_0023C244 = sceDNAS2Abort();
            *step = 90;
        }
        break;
    case 90:
        /* Step 90: wait for the abort to finish, then fail with 127. */
        memset(&status, 0, sizeof(status));
        D_0023C244 = sceDNAS2GetStatus(&status);
        if (status.code == 2) {
            D_0023C244 = 127;
            *step = 99;
        }
        break;
    case 99:
        /* Step 99: a failure: shut the library down and turn the problem checks back on. */
        *step = 0;
        sceDNAS2Shutdown();
        CpInetInterfaceProblemEnable(1);
        if (D_0023C240 != 0) {
            CpInetDnsDispose();
            *step = 98;
        } else {
            return -1;
        }
        break;
    case 98:
        /* Step 98: put the name servers back, then answer -1. */
        *step = 0;
        InetDnsSetAll();
        return -1;
    case 100:
        /* Step 100: passed: shut the library down; 90 percent. */
        *step = 127;
        D_0023C244 = sceDNAS2Shutdown();
        CpInetInterfaceProblemEnable(1);
        if (D_0023C240 != 0) {
            CpInetDnsDispose();
            *step = 101;
        }
        if (*progress < 90) {
            *progress = 90;
        }
        break;
    case 101:
        /* Step 101: put the name servers back. */
        *step = 127;
        InetDnsSetAll();
        break;
    case 127:
        /* Step 127: done, 100 percent. */
        *step = 0;
        if (*progress < 100) {
            *progress = 100;
        }
        return 1;
    }
    return 0;
}

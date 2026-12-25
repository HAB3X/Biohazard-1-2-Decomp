/* FILE 2 ONLY | online > disc check > inetdnas2_f2.c */
/* NETDNAS.BIN (File 2): runs the DNAS check for the game, one step per call. DNAS is Sony's online disc check: before
   the game may go online (or install to the hard disk), Sony's server checks that the disc is a real one. The caller
   runs a step every frame and shows *progress (0 to 100 percent) while it waits.
   Games: File 2 only.
   Versions: Japanese. */
#include "dnas2.h"
#include "collection_f2.h"
#include "online_connection_decls.h"
#include "online_disc_check_decls.h"
#include "online_disc_check_types.h"
#include "capcom/net_sockets.h"
#include "capcom/net_tcp.h"
#include "online_disc_check_f2_decls.h"
#include "sony_dnas_decls.h"
#include "inetdnas2_f2_decls.h"

/* What sceDNAS2InitNoHDD is given: 0x14 bytes. */


int memcmp(const void *a, const void *b, u32 n);
u32 strlen(const char *s);
s32 sceDNAS2InitNoHDD(DnasInitArg *arg, s32 arg1, void *arg2, void *arg3, s32 arg4);

s32 func_006AF0B0(s8 *step, s16 *time, s16 *progress, s32 install);

/* Answers the last error code of the check, 0 when there was none (0x7F when the disc or the server took too long). Its
   caller asks it after a failure.
   Name: from Monster Hunter 1's symbols.
   Games: File 2 only.
   Versions: Japanese. */
s32 InetDNAS2ConnectGetError(void) {
    return D_24B4F0;
}

/* One step of the check before going online (func_006AF0B0 with install 0). Its caller runs it every frame until it
   answers.
   Name: from Monster Hunter 1's symbols.
   Games: File 2 only.
   Versions: Japanese. */
s32 InetDNAS2ConnectNetStart(s8 *step, s16 *time, s16 *progress) {
    return func_006AF0B0(step, time, progress, 0);
}

/* One step of the check before an install to the hard disk (func_006AF0B0 with install 1). Its caller runs it every
   frame until it answers.
   Name: from Monster Hunter 1's symbols.
   Games: File 2 only.
   Versions: Japanese. */
s32 InetDNAS2ConnectInstall(s8 *step, s16 *time, s16 *progress) {
    return func_006AF0B0(step, time, progress, 1);
}

/* One step of the DNAS check: answers 1 when it passed, -1 once it has failed and cleaned up, 0 while it goes on. *time
   is the caller's timer: at 30 a waiting step gives up. Each step sets *progress (percent) for the screen.
     Step map: 0 start (a special network setup, D_24B4EC, uses its own name server); 16 to 18 spin the disc up and wait
     for it (300 tries each); 1 start the network's name lookup and web code; 2 start Sony's DNAS library; 3 set the
     web proxy when the settings have one; 4 ask the server (online or install); 10 wait for the answer; 90 an abort;
     99 a failure; 98 and 101 put the name servers back; 100 shut the library down after a pass; 127 done.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006AF0B0(s8 *step, s16 *time, s16 *progress, s32 install) {
    DnasInitArg arg;
    DnasStatus status;
    char *p;

    switch (*step) {
    case 0:
        /* Step 0: start; turn off the network problem checks while the check runs. */
        D_24B4F0 = 0;
        D_24B4EC = 0;
        if (*CurDevice == 2 && gPadInputPorts->unk8 == 0x4300) {
            D_24B4EC = 1;
        }
        if (D_24B4EC != 0) {
            CpInetDnsDispose();
        }
        CpInetInterfaceProblemEnable(0);
        *step = 0x10;
        *progress = 0;
        D_24B4E8 = 0;
        break;
    case 15:
        /* Step 15 (not reached from step 0): wake the disc drive. */
        sceCdDiskReady(0);
        *step = 1;
        *progress = 3;
        D_24B4E8 = 0;
        break;
    case 16:
        /* Step 16: wait for the disc drive to stand by (300 tries); at time 30 it fails with 0x7F. */
        D_24B4E8++;
        *progress = 1;
        if (sceCdStandby() == 1 || D_24B4E8 > 300) {
            *step = 0x11;
            D_24B4E8 = 0;
        } else if (*time >= 30) {
            D_24B4F0 = 0x7F;
            *step = 0;
            CpInetInterfaceProblemEnable(1);
            if (D_24B4EC != 0) {
                *step = 0x62;
            } else {
                return -1;
            }
        }
        break;
    case 17:
        /* Step 17: wait for the drive's last command to finish. */
        D_24B4E8++;
        *progress = 2;
        if (sceCdSync(1) == 0 || D_24B4E8 > 300) {
            *step = 0x12;
            D_24B4E8 = 0;
        }
        break;
    case 18:
        /* Step 18: wait for the disc to be ready; at time 30 it fails with 0x7F. */
        D_24B4E8++;
        *progress = 3;
        if (sceCdDiskReady(1) == 2 || D_24B4E8 > 300) {
            *step = 1;
            D_24B4E8 = 0;
        } else if (*time >= 30) {
            D_24B4F0 = 0x7F;
            *step = 0;
            CpInetInterfaceProblemEnable(1);
            if (D_24B4EC != 0) {
                *step = 0x62;
            } else {
                return -1;
            }
        }
        break;
    case 1:
        /* Step 1: the name lookup (special setup only) and, when going online, the web code. */
        if (D_24B4EC != 0) {
            CpInetDnsInitialize(MyDomain, 0x79F3D5CA, 0x59F3D5CA);
        }
        if (install == 0) {
            CpInetHttpResolvCacheInitialize();
            CpInetHttpInitialize();
        }
        (*step)++;
        *progress = 5;
        break;
    case 2:
        /* Step 2: start Sony's DNAS library with its work area (64 KiB). */
        memset(D_00750080, 0, 0x10);
        memset(&arg, 0, sizeof(arg));
        arg.unk0 = 1;
        arg.unkC = D_0071FF00;
        arg.unk10 = 0x10000;
        arg.unk4 = D_24AB20;
        arg.unk8 = 8;
        D_24B4F0 = sceDNAS2InitNoHDD(&arg, 0x30, 0, 0, 0);
        if (D_24B4F0 < 0) {
            *step = 0x63;
            break;
        }
        (*step)++;
        *progress = 10;
        break;
    case 3:
        /* Step 3: the proxy from the settings ("host:port"), when one is set (D_24B388 bit 2 picks which). */
        if (D_24B388 != 0) {
            /* match: the cast repeats the sign extension */
            if ((s8)(s32)D_24B388 & 2) {
                strncpy(D_0074FF80, D_672578, 0x100);
            } else {
                strncpy(D_0074FF80, D_672687, 0x100);
            }
            p = D_0074FF80 + strlen(D_0074FF80) - 1;
            do {
                if (*p == ':') {
                    break;
                }
                p--;
            } while (D_0074FF80 < p);
            if (D_0074FF80 < p) {
                *p = 0;
                D_24B4F0 = sceDNAS2SetProxy(1, D_0074FF80, atoi(p + 1));
            }
        }
        if (D_24B4F0 < 0) {
            *step = 0x63;
            break;
        }
        (*step)++;
        *progress = 20;
        break;
    case 4:
        /* Step 4: ask Sony's server: the online check or the install check. */
        switch (install) {
        case 0:
            D_24B4F0 = sceDNAS2AuthNetStart();
            break;
        case 1:
            D_24B4F0 = sceDNAS2AuthInstall();
            break;
        default:
            for (;;) {
            }
        }
        if (D_24B4F0 < 0) {
            *step = 0x63;
            break;
        }
        *step = 10;
        *progress = 30;
        break;
    case 10:
        /* Step 10: wait for the answer: status 5 passed, 6 or 7 failed; each change moves the bar on 10 percent (80 at
           most); at time 30 abort. */
        memset(&status, 0, sizeof(status));
        D_24B4F0 = sceDNAS2GetStatus(&status);
        if (D_24B4F0 < 0) {
            *step = 0x63;
            break;
        }
        if (memcmp(D_00750080, &status, sizeof(status)) != 0) {
            if (*progress < 80) {
                *progress += 10;
            }
            if (status.code == 5) {
                memcpy(D_00750080, &status, sizeof(status));
                *step = 0x64;
                break;
            }
            if (status.code == 6 || status.code == 7) {
                D_24B4F0 = status.subCode;
                *step = 0x63;
                break;
            }
        }
        memcpy(D_00750080, &status, sizeof(status));
        if (*time >= 30) {
            D_24B4F0 = sceDNAS2Abort();
            *step = 0x5A;
        }
        break;
    case 90:
        /* Step 90: wait for the abort to finish, then fail with 0x7F. */
        memset(&status, 0, sizeof(status));
        D_24B4F0 = sceDNAS2GetStatus(&status);
        if (status.code == 2) {
            D_24B4F0 = 0x7F;
            *step = 0x63;
        }
        break;
    case 99:
        /* Step 99: a failure: shut the library down and turn the problem checks back on. */
        *step = 0;
        sceDNAS2Shutdown();
        CpInetInterfaceProblemEnable(1);
        if (D_24B4EC != 0) {
            CpInetDnsDispose();
            *step = 0x62;
        } else {
            return -1;
        }
        break;
    case 98:
        *step = 0;
        InetDnsSetAll();
        return -1;
    case 100:
        /* Step 100: passed: shut the library down; 90 percent. */
        *step = 0x7F;
        D_24B4F0 = sceDNAS2Shutdown();
        CpInetInterfaceProblemEnable(1);
        if (D_24B4EC != 0) {
            CpInetDnsDispose();
            *step = 0x65;
        }
        if (*progress < 90) {
            *progress = 90;
        }
        break;
    case 101:
        *step = 0x7F;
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

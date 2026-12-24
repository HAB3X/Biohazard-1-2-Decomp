/* FILE 2 ONLY | online > disc check > inetdnas2_f2.c */
/* NETDNAS.BIN (File 2): the wrapper that runs DNAS authentication for the game, one step per call. */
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

/* The last error code of the authentication, 0 when there was none.
   File 2 only. */
s32 InetDNAS2ConnectGetError(void) {
    return D_24B4F0;
}

/* Steps the authentication for going online.
   File 2 only. */
s32 InetDNAS2ConnectNetStart(s8 *step, s16 *time, s16 *progress) {
    return func_006AF0B0(step, time, progress, 0);
}

/* Steps the authentication for an installation.
   File 2 only. */
s32 InetDNAS2ConnectInstall(s8 *step, s16 *time, s16 *progress) {
    return func_006AF0B0(step, time, progress, 1);
}

/* One step of the connection: 1 when done, -1 once it has failed and cleaned up, 0 otherwise.
   File 2 only. */
s32 func_006AF0B0(s8 *step, s16 *time, s16 *progress, s32 install) {
    DnasInitArg arg;
    DnasStatus status;
    char *p;

    switch (*step) {
    case 0:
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
        sceCdDiskReady(0);
        *step = 1;
        *progress = 3;
        D_24B4E8 = 0;
        break;
    case 16:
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
        D_24B4E8++;
        *progress = 2;
        if (sceCdSync(1) == 0 || D_24B4E8 > 300) {
            *step = 0x12;
            D_24B4E8 = 0;
        }
        break;
    case 18:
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
        memset(&status, 0, sizeof(status));
        D_24B4F0 = sceDNAS2GetStatus(&status);
        if (status.code == 2) {
            D_24B4F0 = 0x7F;
            *step = 0x63;
        }
        break;
    case 99:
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
        *step = 0;
        if (*progress < 100) {
            *progress = 100;
        }
        return 1;
    }
    return 0;
}

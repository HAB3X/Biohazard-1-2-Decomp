/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/yn/yn_netcnf.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define YnNetcnf_FindUsrName yn_netcnf_search_usr_name
#define YnNetcnf_GetList yn_netcnf_get_list
#define YnNetcnf_LoadFirst yn_netcnf_magicno_check_sub
#define YnNetcnf_SetPath yn_netcnf_get_filename
#define YnNetcnf_SetType yn_netcnf_set_current
#define Yn_ConfigToDev yn_netcnf_work_to_dev
#define Yn_ConfigToIfc yn_netcnf_work_to_ifc
#define Yn_DevToConfig yn_netcnf_dev_to_work
#define Yn_FormatAddress yn_netcnf_num_to_ip

#define Yn_BuildCombos func_005C77C0
#define Yn_GetDeviceKind func_005C8280
#define Yn_FindDevice roomtable_find_by_keys
#define Yn_IfcToConfig voice_params_to_descriptor
#define Yn_Utf8ToSjis convert_three_byte_font_tokens_to_shifted_two_byte_codes
#include "mh2/common.h"
#include "mh2/sif.h"
#include "mh2/yn.h"
#include "mh2/net_save.h"
#include "mh2/text.h"
#include "mh2/net_devices.h"
#include "mh2/libkernl.h"
#include "mh2/netcnfif.h"

void *memset(void *dst, s32 c, u32 n);
s32 sprintf(char *dst, char *fmt, ...);
s32 strcmp(char *a, char *b);
char *strcpy(char *dst, char *src);

s32 NetDev_IsKnownName(char *vendor, char *product);

s32 yn_entry(void);
s32 func_00AC8128(void);
void sceNetcnfifGetList(char *path, s32 type, NetcnfEntry *list, s32 count);
s32 sceNetcnfifLoadEntry(char *path, s32 type, char *usrName, NetcnfData *data);
void func_00AC8DC0(void);
void sceNetcnfifDataInit(NetcnfData *data);

#define YN_WAIT() __asm__ volatile ("nop\n nop\n nop\n nop\n nop\n nop\n nop\n nop")
#define YN_WAIT7() __asm__ volatile ("nop\n nop\n nop\n nop\n nop\n nop\n nop")

extern NetDevice *gNetDevCur;
#define gNetDevice (gNetDevCur)   /* sub_main: the device in use */

extern char gYnNetcnfArgs[128];
extern char gYnNetcnfifArgs[32];

s32 YnNetcnf_LoadModules(YnNetcnf *n);

s32 YnNetcnf_Open(YnNetcnf *n);

s32 YnNetcnf_Close(YnNetcnf *n);

/*
 * Returns the usrName of the type 1 entry whose sysName is name (seen: an
 * entry's attachIfc), or NULL.
 */
extern char D_005FB260[];
extern char D_005EB150[];
extern char D_005FB290[];
extern char D_005EB1C0[];
extern char D_005FB2C0[];
extern s32 D_0023B838;
s32 snap_socket_send_retry(char *path, s32 argLen, char *args, s32 *result, s32 tries);
void empty_adjacent_archive_startup_hook(void);

/* Loads the two network configuration modules and starts netcnfif on a memory card thread, with a work area at
   work + 0x197C0 for its results; -1 if the first result is an error. */
s32 load_netcnf_modules(u8 *work) {
    snap_socket_send_retry(D_005FB260, 0x61, D_005EB150, 0, 0);
    snap_socket_send_retry(D_005FB290, 0x16, D_005EB1C0, 0, 0);
    sceNetcnfifInit();
    D_0023B838 = sceNetcnfifCreateMc2Thread(1);
    if (D_0023B838 < 0) {
        scePrintf(D_005FB2C0, D_0023B838);
    }
    while (sceNetcnfifAllocWorkarea(0x1000) < 0) {
    }
    while (sceNetcnfifCheck() != 0) {
    }
    while (sceNetcnfifGetResult((s32 *)(work + 0x197C0)) < 0) {
    }
    if (*(s32 *)(work + 0x197C0) < 0) {
        return -1;
    }
    sceNetcnfifSetFNoDecode(0);
    empty_adjacent_archive_startup_hook();
    return 0;
}

extern char D_005FB2F0[];
extern s32 D_0023B838;
extern char D_005FB320[];
extern char D_005FB340[];
s32 delete_netcnf_cb_worker(s32);
s32 sceSifSearchModuleByName(char *name);
s32 snap_socket_recv_blocking(s32 id);

/* Stops netcnfif's thread and module use and unloads the two network configuration modules. */
s32 delete_netcnf_worker(void) {
    s32 r = delete_netcnf_cb_worker(D_0023B838);

    if (r < 0) {
        scePrintf(D_005FB2F0, r);
    }
    sceNetcnfifTerm();
    r = sceSifSearchModuleByName(D_005FB320);
    if (0 <= r) {
        snap_socket_recv_blocking(r);
    }
    r = sceSifSearchModuleByName(D_005FB340);
    if (0 <= r) {
        snap_socket_recv_blocking(r);
    }
    return 0;
}

// src: MH2 0x00ACF9A0
// src: MH1 0x00533BD0
char *YnNetcnf_FindUsrName(YnNetcnf *n, char *name) {
    s32 i;

    for (i = 0; i < n->count[1]; i++) {
        if (strcmp(n->list1[i].sysName, name) == 0) {
            return n->list1[i].usrName;
        }
    }
    return NULL;
}

/*
 * Fills netcnf interface data from cfg: PPPoE (user, password, MTU 1454),
 * DHCP or a fixed address, given or negotiated DNS. name gets cfg->name
 * through Yn_SjisToUtf8.
 */
extern char D_005FB358[];
// src: MH2 0x00ACFA60
// src: MH1 0x00533C90
void Yn_ConfigToIfc(YnConfig *cfg, NetcnfData *data, char *name) {
    sceNetcnfifDataInit(data);
    data->auth = 0;
    if (cfg->ifcType3 == 1) {
        data->ifcType = 3;
    } else {
        data->ifcType = 1;
    }
    if (cfg->noPppoe == 0) {
        data->pppoe = 1;
        data->dhcp = 0;
        strcpy(data->authName, cfg->authName);
        strcpy(data->authKey, cfg->authKey);
        strcpy(data->peerName, D_005FB358 /* "*" */);
        data->fAuth = 1;
        data->auth = 4;
        data->prcNego = 0;
        data->accNego = 0;
        data->accmNego = 0;
        data->mtu = 1454;
        data->ifcType = 2;
        data->ifcIdleTimeout = 0;
    } else {
        data->pppoe = 255;
        if (cfg->fixedIp == 0) {
            data->dhcp = 1;
            strcpy(data->dhcpHostname, cfg->dhcpHostname);
        } else {
            data->dhcp = 0;
            Yn_FormatAddress(data->address, cfg->address);
            Yn_FormatAddress(data->netmask, cfg->netmask);
            Yn_FormatAddress(data->gateway, cfg->gateway);
        }
    }
    if (cfg->dnsSet != 0) {
        if (Yn_IsAddressSet(cfg->dns1) != 0) {
            Yn_FormatAddress(data->dns1Address, cfg->dns1);
        }
        if (Yn_IsAddressSet(cfg->dns2) != 0) {
            Yn_FormatAddress(data->dns2Address, cfg->dns2);
        }
        if (data->dns1Address[0] == 0) {
            memset(data->dns1Address, 0, 256);
            memset(data->dns2Address, 0, 256);
            data->dns1Nego = 1;
            data->dns2Nego = 1;
        }
        if (data->dns2Address[0] == 0) {
            memset(data->dns2Address, 0, 256);
        }
    } else if (data->dhcp != 1) {
        data->dns1Nego = 1;
        data->dns2Nego = 1;
    }
    Yn_SjisToUtf8(name, cfg->name);
}

/*
 * Fills netcnf device data from cfg: vendor, product, devType (3 when
 * ifcType3 is 1, else 1) and phyConfig from cfg's ethernet mode.
 */
// src: MH2 0x00ACFDA0
// src: MH1 0x00533FD0
void Yn_ConfigToDev(YnConfig *cfg, NetcnfData *data) {
    sceNetcnfifDataInit(data);
    strcpy(data->vendor, cfg->vendor);
    strcpy(data->product, cfg->product);
    if (cfg->ifcType3 == 1) {
        data->devType = 3;
    } else {
        data->devType = 1;
    }
    switch (cfg->phyConfig) {
    case 0:
    default:
        data->phyConfig = 1;
        break;
    case 1:
        data->phyConfig = 2;
        break;
    case 2:
        data->phyConfig = 3;
        break;
    case 3:
        data->phyConfig = 5;
        break;
    case 4:
        data->phyConfig = 6;
        break;
    }
}

/*
 * Copies the device data's vendor and product into cfg and maps its
 * phyConfig back to cfg's ethernet mode (0 for auto or unknown).
 */
// src: MH2 0x00ACFE90
// src: MH1 0x005340C0
void Yn_DevToConfig(YnConfig *cfg, NetcnfData *data) {
    strcpy(cfg->vendor, data->vendor);
    strcpy(cfg->product, data->product);
    switch (data->phyConfig) {
    case 1:
    default:
        cfg->phyConfig = 0;
        break;
    case 2:
        cfg->phyConfig = 1;
        break;
    case 3:
        cfg->phyConfig = 2;
        break;
    case 5:
        cfg->phyConfig = 3;
        break;
    case 6:
        cfg->phyConfig = 4;
        break;
    }
}

s32 Yn_FindCombination(YnConfig *cfg, YnCombo *combo, s32 n);

s32 Yn_CompareProxy(YnEntryKey *edited, YnEntryKey *inUse);

s32 Yn_IsAddressSet(u8 *addr);

/*
 * Selects entry type 0, 1 or 2: points list, curData and countp at that
 * type's list, data and count.
 */
/* 0 if two network settings records are the same (word 0, the strings at 8 and 0x108 and the halfwords at 4 and 6),
   else -1. */
s32 voice_descriptor_equal(u8 *a, u8 *b) {
    if (*(s32 *)a != *(s32 *)b) {
        return -1;
    }
    if (strncmp((char *)a + 8, (char *)b + 8, 0xFF) != 0) {
        return -1;
    }
    if (*(u16 *)(a + 4) != *(u16 *)(b + 4)) {
        return -1;
    }
    if (strncmp((char *)a + 0x108, (char *)b + 0x108, 0xFF) != 0) {
        return -1;
    }
    return -(*(u16 *)(a + 6) != *(u16 *)(b + 6));
}

s32 Yn_IsAddressSet(u8 *a) {
    s32 i;

    for (i = 0; i < 4; a++, i++) {
        if (*a != 0) {
            return 1;
        }
    }
    return 0;
}

// src: MH2 0x00AD0350
// src: MH1 0x00534580
void YnNetcnf_SetType(YnNetcnf *n, s32 type) {
    n->type = type;
    switch (type) {
    case 0:
        n->list = n->list0;
        n->curData = &n->cur[0];
        n->countp = &n->count[0];
        break;
    case 1:
        n->list = n->list1;
        n->curData = &n->cur[1];
        n->countp = &n->count[1];
        break;
    case 2:
        n->list = n->list2;
        n->curData = &n->cur[2];
        n->countp = &n->count[2];
        break;
    }
}

s32 YnNetcnf_GetCount(YnNetcnf *n);

/*
 * Reads the selected type's *countp entries into list (waiting for the
 * answer). Returns the count, or netcnfif's result when it is 0 or less.
 */
/* Counts the configurations of the device list at work + 0x19AF4, waits for netcnfif and stores the result's count
   through the pointer at work + 0x19AF0; a negative result is returned instead. */
s32 sound_dma_transfer_wait(u8 *work) {
    while (sceNetcnfifGetCount((char *)work + 0x19AF4, *(s32 *)(work + 0x19AE0)) < 0) {
    }
    while (sceNetcnfifCheck() != 0) {
    }
    sceNetcnfifGetResult((s32 *)(work + 0x197C0));
    **(s32 **)(work + 0x19AF0) = *(s32 *)(work + 0x197C0);
    if (*(s32 *)(work + 0x197C0) < 0) {
        return *(s32 *)(work + 0x197C0);
    }
    return **(s32 **)(work + 0x19AF0);
}

// src: MH2 0x00AD0510
// src: MH1 0x00534740
s32 YnNetcnf_GetList(YnNetcnf *n) {
    if (*n->countp == 0) {
        return 0;
    }
    FlushCache(0);
    sceNetcnfifGetList(n->path, n->type, n->list, *n->countp);
    while (sceNetcnfifCheck() != 0) {
    }
    sceNetcnfifGetResult(&n->result);
    if (n->result <= 0) {
        return n->result;
    }
    return *n->countp;
}

void YnNetcnf_LoadCombos(YnNetcnf *n);

s32 YnNetcnf_IsEmpty(YnNetcnf *n);

s32 YnNetcnf_CheckFile(YnNetcnf *n);

/*
 * Loads the first entry of the selected list into a local (retrying until
 * netcnfif takes the call), then reselects savedType. Returns -1 when the
 * result is -15, else 0.
 */
s32 sceNetcnfifCheck(void);
s32 sound_dma_transfer_wait(u8 *);

/* Loads every type 0 configuration into data: counts and lists them, then asks netcnfif for each one's entry. */
void roomlist_populate_and_send(YnNetcnf *n) {
    s32 i;

    memset(n->data, 0, sizeof(n->data));
    YnNetcnf_SetType(n, 0);
    sound_dma_transfer_wait((u8 *)n);
    YnNetcnf_GetList(n);
    for (i = 0; i < n->count[0]; i++) {
        NetcnfData *data = &n->data[i];

        sceNetcnfifDataInit(data);
        FlushCache(0);
        while (sceNetcnfifLoadEntry(n->path, n->type, n->list[i].usrName, data) < 0) {
        }
        while (sceNetcnfifCheck() != 0) {
        }
    }
}

// src: MH2 0x00AD0840
// src: MH1 0x00534A20
s32 YnNetcnf_LoadFirst(YnNetcnf *n) {
    NetcnfData data;

    sceNetcnfifDataInit(&data);
    FlushCache(0);
    while (sceNetcnfifLoadEntry(n->path, n->type, n->list->usrName, &data) < 0) {
    }
    while (sceNetcnfifCheck() != 0) {
    }
    sceNetcnfifGetResult(&n->result);
    YnNetcnf_SetType(n, n->savedType);
    return -(n->result == -15);
}

extern char D_005FB360[];
extern char D_005FB370[];
// src: MH2 0x00AD0910
// src: MH1 0x00534AF0
void YnNetcnf_SetPath(YnNetcnf *n, s32 slot) {
    sprintf(n->path, D_005FB360 /* "mc%d:%s" */, slot, D_005FB370 /* "/BWNETCNF/BWNETDCNF" */);
}

/* Parses a dotted address string into its four bytes (no checks). */
// src: MH2 0x00AD0940
void Yn_ParseAddress(u8 *str, u8 *addr) {
    u8 octet;

    octet = 0;
    for (; *str != 0; str++) {
        if (*str == '.') {
            *addr++ = octet;
            octet = 0;
        } else {
            octet *= 10;
            octet += *str - '0';
        }
    }
    *addr = octet;
}

extern char D_005FB388[];
// src: MH2 0x00AD09B0
// src: MH1 0x00534B90
void Yn_FormatAddress(char *str, u8 *addr) {
    sprintf(str, D_005FB388 /* "%d.%d.%d.%d" */, addr[0], addr[1], addr[2], addr[3]);
}

void Yn_ResetNetDevices(void);

s32 Yn_FindDevice(char *vendor, char *product);

s32 Yn_GetDeviceKind(char *vendor, char *product);

s32 Yn_SelectDevice(s32 i);

void Yn_Utf8ToSjis(char *dstp, char *srcp);

void Yn_SjisToUtf8(char *dstp, char *srcp);

void Yn_UnloadModule(s32 id);

void Yn_LoadModule(char *path, s32 argc, char *argv, void *buf, s32 tries);

/*
 * Fills one YnCombo per type 0 entry: its data, vendor and product, the
 * device kind (Yn_GetDeviceKind) and the attached device's index
 * (Yn_FindDevice). Leaves type 1 selected.
 */
void Yn_BuildCombos(YnNetcnf *n, YnCombo *combo)
{
    s32 i;

    YnNetcnf_SetType(n, 1);
    for (i = 0; i < n->count[0]; i++) {
        combo->vendor = n->data[i].vendor;
        combo->product = n->data[i].product;
        combo->data = &n->data[i];
        if (combo->vendor == NULL || combo->product == NULL) {
            combo->kind = 0;
            combo->device = -1;
        } else {
            combo->kind = Yn_GetDeviceKind(combo->vendor, combo->product);
            combo->device = Yn_FindDevice(combo->vendor, combo->product);
        }
        combo++;
    }
}

/*
 * Fills cfg (cleared first) from interface data: PPPoE user and password,
 * or the DHCP host name or fixed addresses, and the DNS servers when set;
 * cfg->name gets name through Yn_Utf8ToSjis.
 */
void Yn_IfcToConfig(YnConfig *cfg, NetcnfData *data, char *name)
{
    memset(cfg, 0, 2592);
    cfg->ifcType = data->ifcType;
    if (data->pppoe == 1) {
        strcpy(cfg->authName, data->authName);
        strcpy(cfg->authKey, data->authKey);
    } else {
        cfg->noPppoe = 1;
        if (data->dhcp != 255) {
            if (data->dhcp == 1) {
                strcpy(cfg->dhcpHostname, data->dhcpHostname);
            } else {
                cfg->fixedIp = 1;
                Yn_ParseAddress((u8 *)data->address, cfg->address);
                Yn_ParseAddress((u8 *)data->netmask, cfg->netmask);
                Yn_ParseAddress((u8 *)data->gateway, cfg->gateway);
            }
        }
    }
    if (data->dns1Address[0] != 0) {
        cfg->dnsSet = 1;
        Yn_ParseAddress((u8 *)data->dns1Address, cfg->dns1);
        Yn_ParseAddress((u8 *)data->dns2Address, cfg->dns2);
    }
    if (Yn_IsAddressSet(cfg->dns1) == 0) {
        cfg->dnsSet = 0;
        {
            s32 i;

            for (i = 0; i < 4; i++) {
                cfg->dns1[i] = 0;
                cfg->dns2[i] = 0;
            }
        }
    }
    Yn_Utf8ToSjis(cfg->name, name);
}

/* Returns the index of the first combo whose data matches the work settings' device identity, login and addresses, or -1. */
s32 match_compact_settings_to_enumerated_environment_identity_and_addresses(YnConfig *cfg, YnCombo *combo, s32 count);
#ifdef NON_MATCHING   /* stack layout: the original keeps 0x30 more bytes between the interface data and the name buffer (frame 0x2960 against 0x2930), its loop counter and entry pointer swap registers (s1/s2), and it reads the pppoe byte through a fresh sp+0x2705 address (1 extra instruction) */
s32 match_compact_settings_to_enumerated_environment_identity_and_addresses(YnConfig *cfg, YnCombo *combo, s32 count)
{
    s32 i;
    NetcnfData *d;
    char *devVendor;
    char *devProduct;
    u8 *ifcDhcp;
    char *ifcHost;
    s32 addr;
    char name[0x20C];
    NetcnfData ifc;
    NetcnfData dev;

    name[0] = 0;
    Yn_ConfigToIfc(cfg, &ifc, name);
    Yn_ConfigToDev(cfg, &dev);
    devVendor = dev.vendor;
    devProduct = dev.product;
    ifcDhcp = &ifc.dhcp;
    ifcHost = ifc.dhcpHostname;
    for (i = 0; i < count; i++, combo++) {
        d = combo->data;
        if (d != NULL
            && strcmp(d->vendor, devVendor) == 0
            && strcmp(d->product, devProduct) == 0
            && d->dhcp == *ifcDhcp
            && strcmp(d->dhcpHostname, ifcHost) == 0
            && d->pppoe == ifc.pppoe
            && strcmp(d->authName, ifc.authName) == 0
            && strcmp(d->authKey, ifc.authKey) == 0) {
            addr = 0;
            Yn_ParseAddress((u8 *)d->address, (u8 *)&addr);
            if (addr == *(s32 *)cfg->address) {
                addr = 0;
                Yn_ParseAddress((u8 *)d->netmask, (u8 *)&addr);
                if (addr == *(s32 *)cfg->netmask) {
                    addr = 0;
                    Yn_ParseAddress((u8 *)d->gateway, (u8 *)&addr);
                    if (addr == *(s32 *)cfg->gateway) {
                        addr = 0;
                        Yn_ParseAddress((u8 *)d->dns1Address, (u8 *)&addr);
                        if (addr == *(s32 *)cfg->dns1) {
                            addr = 0;
                            Yn_ParseAddress((u8 *)d->dns2Address, (u8 *)&addr);
                            if (addr == *(s32 *)cfg->dns2) {
                                return i;
                            }
                        }
                    }
                }
            }
        }
    }
    return -1;
}
#endif

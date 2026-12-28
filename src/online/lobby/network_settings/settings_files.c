/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > network settings > settings_files.c */
/* NETWK.BIN: the network settings files (Capcom's "Yn" code; Monster Hunter's symbols give the names). The PlayStation
   2 keeps a player's network settings (how to connect: the adapter, the provider's login, addresses) in one file on the
   memory card, BWNETCNF, shared by every online game. This code reads it and writes it through Sony's netcnfif library,
   and turns its entries into the settings screens' work and back. Words used here:
     - the IOP is the PlayStation 2's second processor, which runs the drivers for the memory card, the network
       adapter and the modem; a module is a program loaded onto it.
     - the file holds three lists: combinations (a whole connection: an interface with a device), interfaces (the
       provider's settings) and devices (the adapter or modem).
     - UTF-8 and Shift-JIS are two ways of writing Japanese letters as bytes: the file uses UTF-8, the game Shift-JIS.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release (it has no online play). */

#include "common.h"
#include "capcom/common_9.h"
#include "capcom/sif_2.h"
#include "capcom/yn.h"
#include "capcom/net_save.h"
#include "capcom/text.h"
#include "capcom/net_devices.h"
#include "capcom/libkernl_2.h"
#include "capcom/netcnfif.h"
#include "collection_f2.h"
#include "online_connection_decls.h"
#include "online_lobby_network_settings_decls.h"
#include "online_lobby_network_settings_types.h"
#include "engine_text_decls.h"
#include "settings_files_decls.h"

char D_005FB2C0[] = "sceNetcnfifCreateMc2Thread() failed.(%d)\n";
s32 load_iop_module(char *path, s32 argLen, char *args, s32 *result, s32 tries);

char D_005FB2F0[] = "sceNetcnfifDeleteMc2Thread() failed.(%d)\n";
char D_005FB320[] = "Netcnf_Interface";
char D_005FB340[] = "NET_configuration";
s32 delete_netcnf_cb_worker(s32);
s32 unload_iop_module(s32 id);
char *strcpy(char *dst, char *src);
void sceNetcnfifDataInit(NetcnfData *data);

s32 Yn_IsAddressSet(u8 *addr);
void yn_utf8_to_sjis(char *dstp, char *srcp);
s32 find_device_slot(char *vendor, char *product);
s32 yn_hard_status_check(char *vendor, char *product);
void sceNetcnfifGetList(char *path, s32 type, NetcnfEntry *list, s32 count);
s32 sceNetcnfifLoadEntry(char *path, s32 type, char *usrName, NetcnfData *data);
void yn_netcnf_set_current();
s32 yn_netcnf_magicno_check_sub();
char D_005FB370[] = "/BWNETCNF/BWNETDCNF";
char D_005FB388[] = "%d.%d.%d.%d";


/* The short pause between two tries. match: seven instructions that do nothing, written out as the original has
   them. */
#define YN_WAIT7() __asm__ volatile ("nop\n nop\n nop\n nop\n nop\n nop\n nop")

/* Puts each of the 16 option bytes of the saved network settings (3,197 bytes in) right: any that is not 0, 1 or 2
   becomes 0. Despite its name, nothing here works out a check sum or touches a file. The game calls it just before it
   saves the settings (save_net_settings, and File 2's CnfWork_CopyOutSettings).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x007D3440
// src: MH1 0x0028B2E0
void check_sum_set_cn_file(u8 *settings) {
    s32 i;

    i = 0;
    do {
        if (((s8 *)(settings + i))[0xC7D] < 0 || ((s8 *)(settings + i))[0xC7D] > 2) {
            ((s8 *)(settings + i))[0xC7D] = 0;
        }
        i++;
    } while (i < 16);
}

/* Where the library's answer goes in the settings work. Code note: written as an offset to rebuild the original's
   instructions. */
#define RESULT_AT ((u32)&((YnNetcnf *)0)->result)

/* Gets Sony's network settings library ready. The PS2 has a second processor (the IOP) that runs the memory card
   and network hardware; this loads the two small programs (modules) the library needs onto it, then starts the
   library (netcnfif, Sony's code that reads and writes the network settings file) on a thread, a job that runs
   beside the game's own. The network settings screens' start (run_settings_screens) calls it as they open; the
   player sees nothing but a short wait. Returns -1 when the library's first answer is an error, else 0.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 load_netcnf_modules(u8 *work) {
    load_iop_module(D_005FB260, 0x61, D_005EB150, 0, 0);
    load_iop_module(D_005FB290, 0x16, D_005EB1C0, 0, 0);
    sceNetcnfifInit();
    D_0023B838 = sceNetcnfifCreateMc2Thread(1);
    if (D_0023B838 < 0) {
        scePrintf(D_005FB2C0, D_0023B838);
    }
    /* Each library call is tried until it is taken, then waited for. */
    while (sceNetcnfifAllocWorkarea(0x1000) < 0) {
    }
    while (sceNetcnfifCheck() != 0) {
    }
    while (sceNetcnfifGetResult((s32 *)(work + RESULT_AT)) < 0) {
    }
    if (*(s32 *)(work + RESULT_AT) < 0) {
        return -1;
    }
    sceNetcnfifSetFNoDecode(0);
    empty_adjacent_archive_startup_hook();
    return 0;
}

/* Stops Sony's network settings library and its thread (the job beside the game's own), and unloads its two
   modules from the second processor (the IOP). end_settings_screens calls it as the player leaves the network
   settings screens.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 yn_netcnf_exit(void) {
    s32 r = delete_netcnf_cb_worker(D_0023B838);

    if (r < 0) {
        scePrintf(D_005FB2F0, r);
    }
    sceNetcnfifTerm();
    r = sceSifSearchModuleByName(D_005FB320);
    if (0 <= r) {
        unload_iop_module(r);
    }
    r = sceSifSearchModuleByName(D_005FB340);
    if (0 <= r) {
        unload_iop_module(r);
    }
    return 0;
}

/* Answers the name the player sees for the interface entry stored under the file name given, or nothing (0) when
   there is none. The settings list's drawing and steps call it to show and check each setting's name.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00ACF9A0
// src: MH1 0x00533BD0
char *yn_netcnf_search_usr_name(YnNetcnf *n, char *name) {
    s32 i;

    for (i = 0; i < n->count[1]; i++) {
        if (strcmp(n->list1[i].sysName, name) == 0) {
            return n->list1[i].usrName;
        }
    }
    return NULL;
}

/* Fills an interface entry for the file from the settings screens' work: the provider's login (PPPoE, the kind where
   the provider asks for a login: user name, password, and pieces of data at most 1,454 bytes long), an address the
   provider gives (DHCP) or a fixed one, and the DNS servers (the computers that turn names into addresses), given or
   left to the provider. The name the player sees is the work's, turned into UTF-8. yn_netcnf_pastdata_check builds
   one this way to compare with each saved setting.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00ACFA60
// src: MH1 0x00533C90
void yn_netcnf_work_to_ifc(YnConfig *cfg, NetcnfData *data, char *name) {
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
            yn_netcnf_num_to_ip(data->address, cfg->address);
            yn_netcnf_num_to_ip(data->netmask, cfg->netmask);
            yn_netcnf_num_to_ip(data->gateway, cfg->gateway);
        }
    }
    if (cfg->dnsSet != 0) {
        if (Yn_IsAddressSet(cfg->dns1) != 0) {
            yn_netcnf_num_to_ip(data->dns1Address, cfg->dns1);
        }
        if (Yn_IsAddressSet(cfg->dns2) != 0) {
            yn_netcnf_num_to_ip(data->dns2Address, cfg->dns2);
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
    yn_sjis_to_utf8(name, cfg->name);
}

/* Fills the screens' work, cleared first, from Sony's interface data: the PPPoE user and password, or the DHCP host
   name or fixed addresses, and the DNS servers when set, with the display name turned to Shift-JIS (the way this
   game's font reads Japanese text). yn_backup_allwork calls it to keep last time's settings for comparing.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void yn_netcnf_ifc_to_work(YnConfig *cfg, NetcnfData *data, char *name)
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
    yn_utf8_to_sjis(cfg->name, name);
}

/* Fills a device entry for the file from the settings screens' work: the adapter's maker and product names, its kind
   and the Ethernet speed setting (the screens' 0 to 4 become the file's 1, 2, 3, 5, 6). yn_netcnf_pastdata_check
   builds one this way to compare with each saved setting.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00ACFDA0
// src: MH1 0x00533FD0
void yn_netcnf_work_to_dev(YnConfig *cfg, NetcnfData *data) {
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

/* Copies the adapter's maker and product names from a device entry into the settings screens' work, with the Ethernet
   speed setting (0 for automatic or not known). yn_backup_allwork calls it to keep last time's settings.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00ACFE90
// src: MH1 0x005340C0
void yn_netcnf_dev_to_work(YnConfig *cfg, NetcnfData *data) {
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
#ifdef VERSION_F1_US
extern char D_us_00625E70[];
extern char D_us_00625E80[];
#endif

/* For each saved setting on the card (each "combination": one connection paired with one network adapter), records
   its data, the adapter's maker and product, what kind of device that is and which attached device matches. Leaves
   the file's interface list picked. read_settings_list calls it once the file is read, so the list can show which
   settings can be used.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void yn_netcnf_setup_devwork(YnNetcnf *n, YnCombo *combo)
{
    s32 i;

    yn_netcnf_set_current(n, 1);
    for (i = 0; i < n->count[0]; i++) {
        combo->vendor = n->data[i].vendor;
        combo->product = n->data[i].product;
        combo->data = &n->data[i];
        if (combo->vendor == NULL || combo->product == NULL) {
            combo->kind = 0;
            combo->device = -1;
        } else {
#ifdef VERSION_F1_US    /* US File 1 knows one adaptor by name and takes any other as the second kind */
            if (strcmp(combo->vendor, D_us_00625E70) == 0 && strcmp(combo->product, D_us_00625E80) == 0) {
                combo->kind = 1;
            } else {
                combo->kind = 2;
            }
#else
            combo->kind = yn_hard_status_check(combo->vendor, combo->product);
#endif
            combo->device = find_device_slot(combo->vendor, combo->product);
        }
        combo++;
    }
}

/* Returns the number of the first saved setting (combination) whose data matches the settings in the work (the
   adapter's maker and product, the login and the addresses), or -1. offer_stored_settings and the settings list call
   it to find the setting used last time.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 yn_netcnf_pastdata_check(YnConfig *cfg, YnCombo *combo, s32 count)
{
    NetcnfData *d;
    s32 i;
    char *devVendor;
    char *devProduct;
    u8 *ifcDhcp;
    char *ifcHost;
    u8 *ifcPppoe;
    s32 addr;
    char name[524];
    /* Code note: 48 unused bytes, as the original keeps them above the interface data. */
    struct {
        NetcnfData data;
        u8 gap[48];
    } ifc;
    NetcnfData dev;

    name[0] = 0;
    yn_netcnf_work_to_ifc(cfg, &ifc.data, name);
    yn_netcnf_work_to_dev(cfg, &dev);
    i = 0;
    devVendor = dev.vendor;
    devProduct = dev.product;
    ifcDhcp = &ifc.data.dhcp;
    ifcHost = ifc.data.dhcpHostname;
    ifcPppoe = &ifc.data.pppoe;
    for (; i < count; combo++, i++) {
        d = combo->data;
        if (d != NULL
            && strcmp(d->vendor, devVendor) == 0
            && strcmp(d->product, devProduct) == 0
            && d->dhcp == *ifcDhcp
            && strcmp(d->dhcpHostname, ifcHost) == 0
            && d->pppoe == *ifcPppoe
            && strcmp(d->authName, ifc.data.authName) == 0
            && strcmp(d->authKey, ifc.data.authKey) == 0) {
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

/* Compares two proxy settings (a proxy is a computer the browser sends its requests through): 0 when they are the same
   (on or off, both addresses and both ports), else -1. offer_stored_settings and the settings list call it to see
   whether the proxy settings changed since last time.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 yn_netcnf_pastproxy_check(u8 *a, u8 *b) {
    if (((YnEntryKey *)a)->use != ((YnEntryKey *)b)->use) {
        return -1;
    }
    if (strncmp(((YnEntryKey *)a)->http, ((YnEntryKey *)b)->http, 0xFF) != 0) {
        return -1;
    }
    if (((YnEntryKey *)a)->httpPort != ((YnEntryKey *)b)->httpPort) {
        return -1;
    }
    if (strncmp(((YnEntryKey *)a)->https, ((YnEntryKey *)b)->https, 0xFF) != 0) {
        return -1;
    }
    return -(((YnEntryKey *)a)->httpsPort != ((YnEntryKey *)b)->httpsPort);
}

/* Answers 1 when an IP address (the four numbers that name a computer on the network) has been set, that is when any of
   its four bytes is not 0; else 0. The settings screens call it to show the "done" button only once an address is
   typed, and to fill the file.
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 Yn_IsAddressSet(u8 *a) {
    s32 i;

    for (i = 0; i < 4; a++, i++) {
        if (*a != 0) {
            return 1;
        }
    }
    return 0;
}

/* Picks which of the file's three lists the calls that follow use: 0 combinations, 1 interfaces, 2 devices. The
   file's readers (read_settings_list and the checks below) call it before each list.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00AD0350
// src: MH1 0x00534580
void yn_netcnf_set_current(YnNetcnf *n, s32 type) {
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

/* Asks Sony's settings library how many entries the picked list holds, waits for the answer and keeps it. Returns
   the count, or the error number the library answers. read_settings_list and the checks below call it.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 yn_netcnf_get_num(YnNetcnf *n) {
    while (sceNetcnfifGetCount(n->path, n->type) < 0) {
    }
    while (sceNetcnfifCheck() != 0) {
    }
    sceNetcnfifGetResult(&n->result);
    *n->countp = n->result;
    if (n->result < 0) {
        return n->result;
    }
    return *n->countp;
}

/* Reads the picked list's entries, waiting for them. Returns the count, or the library's answer when that is 0 or less.
   read_settings_list and the checks below call it.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00AD0510
// src: MH1 0x00534740
s32 yn_netcnf_get_list(YnNetcnf *n) {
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

/* Reads every combination in the file into the work: counts and lists them, then loads each one. read_settings_list
   calls it once the three lists are known not to be empty.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void yn_netcnf_net_allload(YnNetcnf *n) {
    s32 i;

    memset(n->data, 0, sizeof(n->data));
    yn_netcnf_set_current(n, 0);
    yn_netcnf_get_num(n);
    yn_netcnf_get_list(n);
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

/* Checks the file is a real settings file (its magic number, a fixed number every such file starts with): tries the
   first entry of the first list that has one (interfaces, then devices, then combinations). Returns -1 when the number
   is wrong, else 0. The settings list's readers call it before trusting the file; a wrong number shows the
   player the "broken file" message.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 yn_netcnf_magicno_check(YnNetcnf *n) {
    n->savedType = n->type;
    yn_netcnf_set_current(n, 1);
    if (yn_netcnf_get_num(n) > 0) {
        yn_netcnf_get_list(n);
        return yn_netcnf_magicno_check_sub(n);
    }
    yn_netcnf_set_current(n, 2);
    if (yn_netcnf_get_num(n) > 0) {
        yn_netcnf_get_list(n);
        return yn_netcnf_magicno_check_sub(n);
    }
    yn_netcnf_set_current(n, 0);
    if (yn_netcnf_get_num(n) > 0) {
        yn_netcnf_get_list(n);
        return yn_netcnf_magicno_check_sub(n);
    }
    return 0;
}

/* Loads the first entry of the picked list and returns -1 when Sony's settings library answers -15 (wrong magic
   number), else 0; then picks the list that was picked before. yn_netcnf_magicno_check calls it for one list.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00AD0840
// src: MH1 0x00534A20
s32 yn_netcnf_magicno_check_sub(YnNetcnf *n) {
    NetcnfData data;

    sceNetcnfifDataInit(&data);
    FlushCache(0);
    while (sceNetcnfifLoadEntry(n->path, n->type, n->list->usrName, &data) < 0) {
    }
    while (sceNetcnfifCheck() != 0) {
    }
    sceNetcnfifGetResult(&n->result);
    yn_netcnf_set_current(n, n->savedType);
    return -(n->result == -15);
}

/* Writes into n the path of the network settings file on the memory card in slot ("mc0:" or "mc1:" then
   /BWNETCNF/BWNETDCNF). read_settings_list calls it before it reads the file.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00AD0910
// src: MH1 0x00534AF0
void yn_netcnf_get_filename(YnNetcnf *n, s32 slot) {
    sprintf(n->path, D_005FB360 /* "mc%d:%s" */, slot, D_005FB370 /* "/BWNETCNF/BWNETDCNF" */);
}

/* Turns an address written as text ("192.168.0.1") into its four bytes (it does not check the text). The settings
   file's readers call it on each address the file stores as text.
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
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

/* Writes the four bytes of an IP address as text, "a.b.c.d". yn_netcnf_work_to_ifc calls it to store an address in
   the file.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00AD09B0
// src: MH1 0x00534B90
void yn_netcnf_num_to_ip(char *str, u8 *addr) {
    sprintf(str, D_005FB388 /* "%d.%d.%d.%d" */, addr[0], addr[1], addr[2], addr[3]);
}

/* Stops the network adapter or modem in use, if any, and looks for the attached ones again. The settings screens'
   start (run_settings_screens) calls it, so the list sees what is plugged in now.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void shutdown_net_interface(void) {
    if (CurDevice != 0) {
        DeviceRollbackDriver();
    }
    DeviceSelectInitialize();
    DeviceUpdateStatus();
}

/* Answers the place (0 to 34) of the attached adapter or modem with this maker and product name in the list of
   attached devices, or -1; it looks through all 35 places. yn_netcnf_setup_devwork calls it for each saved setting.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 find_device_slot(char *vendor, char *product) {
    s32 i;
    DEVW *d;

    for (i = 0; i < 35; i++) {
        d = &DeviceWork[i];
        if (d->state != -1 && strcmp(d->vendor, vendor) == 0 && strcmp(d->product, product) == 0) {
            return i;
        }
    }
    return -1;
}

/* Answers the state of the adapter or modem with this maker and product name: 0 not attached, 1 ready, 2 attached but
   not ready. yn_netcnf_setup_devwork calls it for each saved setting, so the list can grey out settings whose
   adapter is missing.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 yn_hard_status_check(char *vendor, char *product) {
    s32 i;
    DEVW *d;

    for (i = 0; i < 35; i++) {
        d = &((DEVW *)DeviceWork)[i];
        if (d->state != -1 && strcmp(d->vendor, vendor) == 0 && strcmp(d->product, product) == 0) {
            if (d->state == 1) {
                return 1;
            }
            return 2;
        }
    }
    return 0;
}

/* Takes adapter or modem n into use and loads its driver (the program that runs it), despite "check" in the name.
   Returns 1 when it did, -2 when the device is not ready; with one already in use, 0 when that is n and -1 when it is
   another. offer_stored_settings and the settings list call it when the player's setting is about to be used.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x00A07600 (the code of yn_hard_select_set)
s32 yn_hard_type_check(s32 n) {
    s32 cur;
    DEVW *d;

    d = &((DEVW *)DeviceWork)[n];
    cur = CurDevice;
    if (cur != 0) {
        return -(cur != (s32)d);
    }
#ifdef VERSION_F1_US    /* US File 1 also wants the device marked usable */
    if (d->unk08 != 1) {
        return -2;
    }
#endif
    if (d->state != 1) {
        return -2;
    }
    CurDevice = (s32)d;
    DeviceLoadDriver(cur, d);
    DeviceLoadDriver2();
    return 1;
}

/* Answers the Shift-JIS code for a Japanese kana letter (hiragana or katakana) given as the last two bytes of its UTF-8
   code; any other letter becomes the long-vowel dash. UTF-8 and Shift-JIS are two ways of storing Japanese letters as
   numbers: Sony's settings file uses UTF-8, this game's font Shift-JIS. yn_utf8_to_sjis calls it for each letter.
   The ranges (last two bytes of the UTF-8 code): 0x8181 to 0x81BF and 0x8280 to 0x8293 are the hiragana; 0x82A1 to
   0x82BF, 0x8380 to 0x839F and 0x83A0 to 0x83B6 the katakana.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
static inline u16 utf8_kana_to_sjis(u16 code) {
    if (code >= 0x8181 && code < 0x81C0) {
        code += 0x11E;
    } else if (code >= 0x8280 && code < 0x8294) {
        code += 0x5E;
    } else if (code >= 0x82A1 && code < 0x82C0) {
        code += 0x9F;
    } else if (code >= 0x8380 && code < 0x83A0) {
        code -= 0x21;
    } else if (code >= 0x83A0 && code < 0x83B7) {
        code -= 0x20;
    } else {
        code = 0x815B;
    }
    return code;
}

/* Copies src to dst, turning each three-byte UTF-8 letter into its two-byte Shift-JIS code (kana; any other becomes the
   long-vowel dash). Plain letters and numbers are copied as they are. The settings screens call it to show the
   settings' names, which the file stores in UTF-8.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 yn_utf8_to_sjis
void yn_utf8_to_sjis(char *dst, char *srcp) {
    u8 *src = (u8 *)srcp;
    s32 code;

    while ((code = *src) != 0) {
        if (code >= 0x80) {
            code = (src[1] << 8) + src[2];
            src += 3;
            code = utf8_kana_to_sjis(code);
            dst[0] = code >> 8;
            dst[1] = code;
            dst += 2;
        } else {
            *dst = code;
            src++;
            dst++;
        }
    }
    *dst = 0;
}

/* Answers the last two bytes of the UTF-8 code for a Shift-JIS kana letter; any other becomes the long-vowel dash.
   yn_sjis_to_utf8 calls it for each letter. The Shift-JIS ranges: 0x829F to 0x82F1 are the hiragana, 0x8340 to
   0x8396 the katakana.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
static inline u16 sjis_kana_to_utf8(u16 code) {
    if (code >= 0x829F && code < 0x82DE) {
        code -= 0x11E;
    } else if (code >= 0x82DE && code < 0x82F2) {
        code -= 0x5E;
    } else if (code >= 0x8340 && code < 0x835F) {
        code -= 0x9F;
    } else if (code >= 0x835F && code < 0x837F) {
        code += 0x21;
    } else if (code >= 0x8380 && code < 0x8397) {
        code += 0x20;
    } else {
        code = 0x83BC;
    }
    return code;
}

/* Copies src to dst, turning each two-byte Shift-JIS letter into its three-byte UTF-8 code, and stops before the result
   reaches 256 bytes. yn_netcnf_work_to_ifc calls it to store a setting's name in the file.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 yn_sjis_to_utf8
void yn_sjis_to_utf8(char *dstp, char *srcp) {
    u8 *dst = (u8 *)dstp;
    u8 *src = (u8 *)srcp;
    s32 n = 0;
    s32 code;

    while ((code = *src) != 0) {
        if (code >= 0x80) {
            if (n >= 0xFD) {
                break;
            }
            code = ((code & 0xFF) << 8) + src[1];
            src += 2;
            code = sjis_kana_to_utf8(code);
            dst[0] = 0xE3;
            n += 3;
            dst[1] = code >> 8;
            dst[2] = code;
            dst += 3;
        } else {
            if (n >= 0xFF) {
                break;
            }
            *dst = code;
            src++;
            dst++;
            n++;
        }
    }
    *dst = 0;
}

/* Stops a module (a small program) on the second processor (the IOP) and unloads it, trying each call until it is
   taken. yn_netcnf_exit calls it for the settings library's two modules.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 unload_iop_module(s32 id) {
    s32 ret;
    s32 result;

    while ((ret = sceSifStopModule(id, 0, 0, &result)) < 0) {
        YN_WAIT7();
    }
    if (0 <= ret) {
        while ((ret = sceSifUnloadModule(id)) < 0) {
            YN_WAIT7();
        }
    }
    return ret;
}

/* load_iop_module: iop stands for second processor (IOP).
   Loads a module (a small program) onto the IOP, and starts it too when result is given. Tries tries times, or for
   ever when tries is 0. load_netcnf_modules calls it for the settings library's two modules.
   Returns the library's answer (below 0 when it failed).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 load_iop_module(char *path, s32 argLen, char *args, s32 *result, s32 tries) {
    s32 ret;
    s32 i;

    /* Load only. */
    if (result == 0) {
        if (tries == 0) {
            while ((ret = sceSifLoadModule(path, argLen, args)) < 0) {
                YN_WAIT7();
            }
        } else {
            for (i = 0; i < tries; i++) {
                ret = sceSifLoadModule(path, argLen, args);
                if (0 <= ret) {
                    return ret;
                }
                YN_WAIT7();
            }
        }
    } else {
        /* Load and start. */
        if (tries == 0) {
            while ((ret = sceSifLoadStartModule(path, argLen, args, result)) < 0) {
                YN_WAIT7();
            }
        } else {
            for (i = 0; i < tries; i++) {
                ret = sceSifLoadStartModule(path, argLen, args, result);
                if (0 <= ret) {
                    return ret;
                }
                YN_WAIT7();
            }
        }
    }
    return ret;
}

/* Sets how the settings screens start (mode) and sends them back to their first step; then it calls an empty function
   and sets a mark of the text drawing (set_active_font_render_flag 1). Despite its name, the value picks no font.
   File 1's settings session (NetSettings_RunSession), end_settings_screens and File 2's front end call it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 set_yn_font(s32 value) {
    gNetSettingsStartMode = value;
    gNetSettingsStep = 0;
    func_001B5F30();
    set_active_font_render_flag(1);
    return 0;
}

/* A text this file uses. */
char D_005FB358[] = "*";

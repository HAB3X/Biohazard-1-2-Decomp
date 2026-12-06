/* NETWK.BIN, File 2: the connection screen's device and settings lists (File 1 has a different function at this
   address; see src/shared/netwk/yn_dialog.c, whose skip entry stays). */
#include "common.h"
#include "mh1/types.h"
#include "netwk_yn.h"
#include "mh2/yn.h"

extern char D_005FC5F8[], D_005FDD48[], f2_D_005FC610[], D_005FC628[];
int sprintf();
void str_outmode(u32 colour);
char *strcpy();
char *yn_netcnf_search_usr_name(u8 *netcnf, u8 *entry);
void convert_three_byte_font_tokens_to_shifted_two_byte_codes(char *dst, char *src);
void func_005C4650(char *dst, u8 *src, s32 len);
void Yn_Print(s16 x, s16 y, char *text);

/* Draws the two settings entries shown (greyed when not usable) and, once there are two or more, the device chosen. */
void func_005CB870(void) {
    char name[0x100];
    char text[0x100];
    char *found;
    s32 i;
    s32 idx;
    u8 *dev;
    s32 off; /* match: the offset is its own local so that the sum reads it first (addu a0,v0,a0) */

    str_outmode(0x80808080);
    for (i = 0; i < 2; i++) {
        if (D_0023C224->unk1E + i >= D_0023C224->unk24) {
            break;
        }
        idx = D_0023C224->unk14 + i;
        if (D_0023C224->entries[idx].id == -1) {
            str_outmode(0x80000080);
        } else if (D_0023C224->entries[idx].state == 1 && *(s8 *)((u8 *)D_0023C224 + idx * 0x1340 + 0xB700) != 0 &&
                   *(s32 *)((u8 *)D_0023C224 + idx * 0x1340 + 0xC200) == 2 &&
                   *(u8 *)((u8 *)D_0023C224 + idx * 0x1340 + 0xC225) == 0xFF) {
            str_outmode(0x80000080);
        } else if (D_0023C224->entries[idx].state == 2) {
            str_outmode(0x80404040);
        }
        found = yn_netcnf_search_usr_name((u8 *)D_0023C224 + 0x1180, (u8 *)D_0023C224 + (D_0023C224->unk14 + i) * 0x1340 + 0xAF00);
        if (found == 0 || D_0023C224->entries[D_0023C224->unk14 + i].state == 2) {
            str_outmode(0x80000080);
            strcpy(name, D_005FC5F8);
        } else {
            func_005C4650(text, (u8 *)found, 0x2C);
            convert_three_byte_font_tokens_to_shifted_two_byte_codes(name, text);
        }
        sprintf(text, D_005FDD48, (i + 1) + D_0023C224->unk14, name);
        Yn_Print(0x2C, i * 0x1A + 0xCC, text);
        str_outmode(0x80808080);
    }
    if (D_0023C224->unk10 >= 2) {
        s32 n = D_0023C224->unk13;
        s32 st = D_0023C224->entries[n].state;

        if (st == 0 || (st == 1 && (off = n * 0x1340, dev = (u8 *)(off + (s32)D_0023C224), *(s8 *)(dev + 0xB700) != 0) &&
                        *(s32 *)(dev + 0xC200) == 2 && *(u8 *)(dev + 0xC225) == 0xFF)) {
            strcpy(name, f2_D_005FC610);
        } else {
            sprintf(name, D_005FC628, D_0023C224->entries[n].name, D_0023C224->entries[n].vendor);
        }
        Yn_Print(0x2C, 0x109, name);
    }
}

extern char D_005FC870[], f2_D_005FC890[], D_005FC8B0[], D_005FC8D0[], D_005FC8F0[], f2_D_005FC910[];
extern char f2_D_005FC930[], D_005FC950[], D_005FC970[], D_005FC990[], D_005FA330[], D_005FDDC8[];
extern char *D_005EBD50[]; /* the kinds of connection */
void yn_dialog_font_ip_sub(char *dst, u8 *src);
void Yn_CopyForPrint(char *dst, u8 *src, s32 len);
void sceNetcnfifConvAuthname(char *src, char *dst, s32 len);

/* The summary of the chosen connection settings: its name, kind, login or addresses. */
void func_005CC750(void) {
    char raw[0x200];
    char text[0x200];
    YnEntry *e;
    NetcnfData *config;
    s32 kind;
    s32 y;
    u8 *dev;
    s32 off; /* match: the offset is its own local, so that the sum reads it first */

    y = 0x82;
    e = &D_0023C224->entries[D_0023C224->unk13];
    config = (NetcnfData *)e->config;
    if (e->state == 1 && ((off = D_0023C224->unk13 * 0x1340, dev = (u8 *)(off + (s32)D_0023C224), *(s8 *)(dev + 0xB700) == 0) ||
                          *(s32 *)(dev + 0xC200) != 2 || *(u8 *)(dev + 0xC225) != 0xFF)) {
        sprintf(raw, D_005FC870, e->name, e->vendor);
        Yn_CopyForPrint(text, (u8 *)raw, 0x2E);
    } else {
        str_outmode(0x80000080);
        strcpy(text, f2_D_005FC890);
    }
    str_outmode(0x80808080);
    Yn_Print(0x44, y, text);
    y += 0x19;
    if (config != 0 && e->state == 1 &&
        (e->state != 1 || (off = D_0023C224->unk13 * 0x1340, dev = (u8 *)(off + (s32)D_0023C224), *(s8 *)(dev + 0xB700) == 0) ||
         *(s32 *)(dev + 0xC200) != 2 || *(u8 *)(dev + 0xC225) != 0xFF)) {
        switch (config->phyConfig) {
        case 1:
            kind = 0;
            break;
        case 2:
            kind = 1;
            break;
        case 3:
            kind = 2;
            break;
        case 5:
            kind = 3;
            break;
        case 6:
            kind = 4;
            break;
        }
        sprintf(raw, D_005FC8B0, D_005EBD50[kind]);
        Yn_CopyForPrint(text, (u8 *)raw, 0x2C);
        Yn_Print(0x44, y, text);
        y += 0x19;
        if (config->pppoe == 1) {
            Yn_CopyForPrint(raw, (u8 *)config->authName, 0x1C);
            sceNetcnfifConvAuthname(raw, text, 0x100);
            sprintf(raw, D_005FC8D0, text);
            Yn_Print(0x44, y, raw);
            y += 0x19;
        } else if (config->dhcp == 1) {
            if (config->dhcpHostname[0] == 0) {
                strcpy(raw, D_005FA330);
            } else {
                Yn_CopyForPrint(raw, (u8 *)config->dhcpHostname, 0x1C);
            }
            sprintf(text, D_005FC8F0, raw);
            Yn_Print(0x44, y, text);
            y += 0x19;
        } else if (config->address[0] != 0) {
            yn_dialog_font_ip_sub(text, (u8 *)config->address);
            sprintf(raw, f2_D_005FC910, text);
            Yn_Print(0x44, y, raw);
            y += 0x19;
            yn_dialog_font_ip_sub(text, (u8 *)config->netmask);
            sprintf(raw, f2_D_005FC930, text);
            Yn_Print(0x44, y, raw);
            y += 0x19;
            yn_dialog_font_ip_sub(text, (u8 *)config->gateway);
            sprintf(raw, D_005FC950, text);
            Yn_Print(0x44, y, raw);
            y += 0x19;
        }
        if (config->dns1Address[0] == 0) {
            strcpy(raw, D_005FA330);
        } else {
            yn_dialog_font_ip_sub(raw, (u8 *)config->dns1Address);
        }
        sprintf(text, D_005FC970, raw);
        Yn_Print(0x44, y, text);
        if (config->dns2Address[0] == 0) {
            if (config->dns1Address[0] == 0) {
                strcpy(raw, D_005FA330);
            } else {
                strcpy(raw, D_005FDDC8);
            }
        } else {
            yn_dialog_font_ip_sub(raw, (u8 *)config->dns2Address);
        }
        sprintf(text, D_005FC990, raw);
        Yn_Print(0x44, y + 0x19, text);
    }
}

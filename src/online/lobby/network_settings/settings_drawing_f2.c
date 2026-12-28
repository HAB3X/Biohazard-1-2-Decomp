/* FILE 2 ONLY | online > lobby > network settings > settings_drawing_f2.c */
/* NETWK.BIN, File 2: the network settings screens' drawing that differs from the shared settings_drawing.c: the list of
   saved connection settings (Sony's network configuration file on the memory card, netcnf) with the adapter chosen, the
   summary of one setting, the line printer that puts the card slot's number in a line, and the copy that shortens long
   names for display. yn_ is Capcom's prefix for these screens. Places are screen dots; lines are 25 or 26 dots apart.
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_yn.h"
#include "capcom/yn.h"
#include "options.h"
#include "collection_f2.h"
#include "sce.h"
#include "engine_text_decls.h"
#include "online_lobby_network_settings_decls.h"
#include "settings_drawing_f2_decls.h"

void Yn_CopyShortened(u8 *dst, u8 *src, s32 max);
s32 yn_mc_get_current(u8 *);

/* The name the card's setting n was read under (its interface name). Code note: worked out as a plain sum to rebuild
   the original's order of adds. */
#define SETTING_NAME(n) ((char *)gNetSettingsWork + (n) * 0x1340 + 0xAF00)

/* Draws two rows of the saved connection settings list from the first row shown, each "number. name", then the line
   for the entry under the cursor. The player sees the settings list of the network settings screens; yn_message_font
   draws it every frame while that list is up.
   Colours: plain white (0x80808080); red (0x80000080) for an empty entry or a dial-up (modem) setting, which this game
   cannot use. An entry the list marks as not usable (state 2), or whose name is not found on the card, is drawn in
   red with "cannot be used" in place of its name. (The code first sets dark grey, 0x80404040, for state 2, but the
   red always replaces it before anything is drawn, so the grey is never seen.)
   Last, once the list is set up (its detail level is 2 from the list's first step), the line for the entry under the
   cursor: its adapter's name and maker, or "connection device: cannot be used".
   Names are shortened to fit (Yn_CopyShortened) and turned from UTF-8, the way Sony's settings file stores text, into
   Shift-JIS, the way this game's font reads Japanese text.
   Name: from Monster Hunter 1's symbols.
   Games: File 2 only.
   Versions: Japanese. */
void yn_connect_font_sub(void) {
    char name[256];
    char text[256];
    char *found;
    s32 i;
    s32 idx;
    u8 *dev;
    s32 off; /* Code note: its own local, to rebuild the original's order of adds. */

    yn_set_pal(0x80808080);
    /* Two rows, 26 dots apart from 204 down: the colour by the entry's state, then its shortened name. */
    for (i = 0; i < 2; i++) {
        if (gNetSettingsWork->unk1E + i >= gNetSettingsWork->entryCount) {
            break;
        }
        idx = gNetSettingsWork->listTop + i;
        if (gNetSettingsWork->entries[idx].id == -1) {
            yn_set_pal(0x80000080);
        } else if (gNetSettingsWork->entries[idx].state == 1 && HAS_PHONE((u8 *)gNetSettingsWork + idx * 0x1340) != 0 &&
                   IFC_TYPE((u8 *)gNetSettingsWork + idx * 0x1340) == 2 &&
                   PPPOE((u8 *)gNetSettingsWork + idx * 0x1340) == 0xFF) {
            yn_set_pal(0x80000080);
        } else if (gNetSettingsWork->entries[idx].state == 2) {
            yn_set_pal(0x80404040);
        }
        found = yn_netcnf_search_usr_name((YnNetcnf *)gNetSettingsWork->unk1180,
                                          SETTING_NAME(gNetSettingsWork->listTop + i));
        if (found == 0 || gNetSettingsWork->entries[gNetSettingsWork->listTop + i].state == 2) {
            yn_set_pal(0x80000080);
            strcpy(name, D_005FC5F8);
        } else {
            Yn_CopyShortened((u8 *)text, (u8 *)found, 0x2C);
            yn_utf8_to_sjis(name, text);
        }
        sprintf(text, D_005FDD48, (i + 1) + gNetSettingsWork->listTop, name);
        yn_printf(0x2C, i * 0x1A + 0xCC, text);
        yn_set_pal(0x80808080);
    }
    /* The adapter of the entry the cursor is on, at 265 down. */
    if (gNetSettingsWork->listDetail >= 2) {
        s32 n = gNetSettingsWork->cursor;
        s32 st = gNetSettingsWork->entries[n].state;

        if (st == 0 || (st == 1 && (off = n * 0x1340, dev = (u8 *)(off + (s32)gNetSettingsWork), HAS_PHONE(dev) != 0) &&
                        IFC_TYPE(dev) == 2 && PPPOE(dev) == 0xFF)) {
            strcpy(name, f2_D_005FC610);
        } else {
            sprintf(name, D_005FC628, gNetSettingsWork->entries[n].name, gNetSettingsWork->entries[n].vendor);
        }
        yn_printf(0x2C, 0x109, name);
    }
}

/* Draws the summary of the chosen connection setting, one line under another 25 dots apart from 130 down. The player
   sees it when they look at one setting; yn_dialog_font_sub draws it every frame while that summary is up. The lines:
   - the adapter (name and maker), or "cannot be used" in red;
   - the kind of connection;
   - for a PPPoE setting (the kind where the provider asks for a login): the login name; for a DHCP setting (the
     kind where the provider hands the console its address): the console's host name; else the fixed addresses:
     the console's address, the netmask (which addresses count as the home network) and the router's address;
   - the two name servers (the computers that turn site names into addresses). An empty first one shows a stand-in
     text; an empty second one shows the same stand-in when the first is empty too, else the "not set" text.
   An empty host name shows the stand-in too.
   Name: from Monster Hunter 1's symbols.
   Games: File 2 only.
   Versions: Japanese. */
void yn_dialog_font_setting(void) {
    char raw[512];
    char text[512];
    YnEntry *e;
    NetcnfData *config;
    s32 kind;
    s32 y;
    u8 *dev;
    s32 off; /* Code note: its own local, to rebuild the original's order of adds. */

    y = 0x82;
    e = &gNetSettingsWork->entries[gNetSettingsWork->cursor];
    config = (NetcnfData *)e->config;
    /* The adapter line, or "cannot be used" in red. Then back to white. */
    if (e->state == 1 &&
        ((off = gNetSettingsWork->cursor * 0x1340, dev = (u8 *)(off + (s32)gNetSettingsWork), HAS_PHONE(dev) == 0) ||
         IFC_TYPE(dev) != 2 || PPPOE(dev) != 0xFF)) {
        sprintf(raw, D_005FC870, e->name, e->vendor);
        Yn_CopyForPrint(text, (u8 *)raw, 0x2E);
    } else {
        yn_set_pal(0x80000080);
        strcpy(text, f2_D_005FC890);
    }
    yn_set_pal(0x80808080);
    yn_printf(0x44, y, text);
    y += 0x19;
    if (config != 0 && e->state == 1 &&
        (e->state != 1 ||
         (off = gNetSettingsWork->cursor * 0x1340, dev = (u8 *)(off + (s32)gNetSettingsWork), HAS_PHONE(dev) == 0) ||
         IFC_TYPE(dev) != 2 || PPPOE(dev) != 0xFF)) {
        /* The kind of connection (its text from D_005EBD50). */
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
        yn_printf(0x44, y, text);
        y += 0x19;
        /* PPPoE: the login name; DHCP: the host name; else the fixed addresses. */
        if (config->pppoe == 1) {
            Yn_CopyForPrint(raw, (u8 *)config->authName, 0x1C);
            sceNetcnfifConvAuthname(raw, text, 0x100);
            sprintf(raw, D_005FC8D0, text);
            yn_printf(0x44, y, raw);
            y += 0x19;
        } else if (config->dhcp == 1) {
            if (config->dhcpHostname[0] == 0) {
                strcpy(raw, D_005FA330);
            } else {
                Yn_CopyForPrint(raw, (u8 *)config->dhcpHostname, 0x1C);
            }
            sprintf(text, D_005FC8F0, raw);
            yn_printf(0x44, y, text);
            y += 0x19;
        } else if (config->address[0] != 0) {
            yn_dialog_font_ip_sub((u8 *)text, (u8 *)config->address);
            sprintf(raw, f2_D_005FC910, text);
            yn_printf(0x44, y, raw);
            y += 0x19;
            yn_dialog_font_ip_sub((u8 *)text, (u8 *)config->netmask);
            sprintf(raw, f2_D_005FC930, text);
            yn_printf(0x44, y, raw);
            y += 0x19;
            yn_dialog_font_ip_sub((u8 *)text, (u8 *)config->gateway);
            sprintf(raw, D_005FC950, text);
            yn_printf(0x44, y, raw);
            y += 0x19;
        }
        /* The two name servers. */
        if (config->dns1Address[0] == 0) {
            strcpy(raw, D_005FA330);
        } else {
            yn_dialog_font_ip_sub((u8 *)raw, (u8 *)config->dns1Address);
        }
        sprintf(text, D_005FC970, raw);
        yn_printf(0x44, y, text);
        if (config->dns2Address[0] == 0) {
            if (config->dns1Address[0] == 0) {
                strcpy(raw, D_005FA330);
            } else {
                strcpy(raw, D_005FDDC8);
            }
        } else {
            yn_dialog_font_ip_sub((u8 *)raw, (u8 *)config->dns2Address);
        }
        sprintf(text, D_005FC990, raw);
        yn_printf(0x44, y + 0x19, text);
    }
}

/* Draws a message line at (x, y), in dots; a gap mark in it is replaced by the memory card slot's number (in
   full-width digits, the wide form Japanese text uses, when the language is Japanese), between two colour tags that
   colour the number. The settings screens' drawing calls it for their memory card messages (shared code names it
   Yn_PrintLine and yn_print_line), so the player reads "the memory card in slot 1" with the slot they use.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Yn_PrintSlotLine(s16 x, s16 y, char *msg) {
    char name[16];
    char mark[16];
    char out[128];
    char line[128];
    char *p;
    char *rest;

    out[0] = 0;
    rest = line;
    strcpy(rest, msg);
    if ((p = strstr(rest, D_005FC9A8)) != NULL) {
        *p = 0;
        strcat(out, rest);
        strcat(out, D_005FC9B0);
        rest = p + 2;
        sprintf(mark, D_005FDDC0, yn_mc_get_current(D_0024B4D0 + 0x10D8) + 1);
        if (gOptions.language == 0) {
            Text_WidenToDoubleByte(mark, name);
        } else {
            strcpy(name, mark);
        }
        strcat(out, name);
        strcat(out, D_005FC9B8);
    }
    strcat(out, rest);
    draw_tagged_text_line(x, y, out, 0);
}

/* Copies a name from src to dst for display, doubling each % (so the printer shows it), and ends it with ".." once it
   passes max - 3 letters. In UTF-8 (the way Sony's settings file stores text) a Japanese letter takes three bytes of
   memory; it counts as 2 here, since it is drawn twice as wide. yn_connect_font_sub uses it for the settings' names,
   so a long name fits its row.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Yn_CopyShortened(u8 *dst, u8 *src, s32 max) {
    s32 i;
    s32 n;
    u8 *last;

    if (src != NULL) {
        n = 0;
        /* Letter by letter: a Japanese letter (three bytes) whole, else one plain letter (a % twice). */
        while (*src != 0) {
            last = dst;
            if (*src >= 0x80) {
                *dst = *src;
                n += 2;
                dst[1] = src[1];
                dst[2] = src[2];
                src += 3;
                dst += 3;
            } else {
                if (*src == '%') {
                    *dst++ = '%';
                }
                n++;
                *dst++ = *src++;
            }
            /* Too long: back to the last whole letter and end with "..". */
            if (n > max - 3) {
                dst = last;
                for (i = 0; i < 2; i++) {
                    *dst++ = '.';
                }
                break;
            }
        }
    }
    *dst = 0;
}

/* Texts this file uses. */
/* 接続機器:%s/%s: connected device: maker and product */
char D_005FC628[] = "\220\332\221\261\213@\212\355:%s/%s";
char D_005FC9A8[] = "%s";

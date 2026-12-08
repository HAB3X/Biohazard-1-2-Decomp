/* GAME.BIN (File 1 only): filling the text window with a message's text. File 2 has no such functions. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "sce.h"

/* A text window of the message screen: the speaker line and the text line. */
typedef struct {
    u8 pad0[0x28];
    char speaker[0x40]; /* 0x28 */
    char text[0x80];    /* 0x68 */
} TextWindow;

extern u8 D_0048BBE0[];
extern s32 D_00360010[];
extern u8 D_0048BF7D[];
extern char D_0070DBA8[];   /* "same time" */
extern char D_0070DBB8[];   /* the same marker in Japanese */
extern char D_0070DBC8[];   /* a bar before the text */

char *strchr(const char *s, s32 c);
void func_006AB960(char *src, char *dst);

/* Puts the message text into the speaker line. When the local player is the speaker and the first line says
   "same time", only the text after that line is kept. */
void set_window_text_en(TextWindow *window, char *id) {
    char text[0x40];
    char line[0x40];
    char *eol;

    func_006AB960(id, text);
    if (D_0048BBE0[D_00360010[0]] == D_0048BF7D[0] + 1) {
        strcpy(line, text);
        eol = strchr(line, 0xA);
        if (eol != NULL) {
            *eol = 0;
            if (strcmp(line, D_0070DBA8) == 0) {
                strcpy(window->speaker, strchr(text, 0xA) + 1);
                return;
            }
        }
    }
    strcpy(window->speaker, text);
}

/* Like set_window_text_en for the Japanese text: the text after the marker line gets a bar in front of it. */
void set_window_text_jp(TextWindow *window, char *id) {
    char text[0x80];
    char line[0x80];
    char *eol;
    char *rest;

    func_006AB960(id, text);
    if (D_0048BBE0[D_00360010[0]] == D_0048BF7D[0] + 1) {
        strcpy(line, text);
        eol = strchr(line, 0xA);
        if (eol != NULL) {
            *eol = 0;
            if (strcmp(line, D_0070DBB8) == 0) {
                rest = strchr(text, 0xA) + 1;
                sprintf(window->text, D_0070DBC8, rest);
                return;
            }
        }
    }
    strcpy(window->text, text);
}

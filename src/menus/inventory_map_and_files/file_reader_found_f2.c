// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | menus > inventory map and files > file_reader_found_f2.c */
/* File 2's file reader opened from the list of files that were found. */

#include "common.h"
#include "file_reader_found_f2.h"

/* Opens the nth file that was found in the file reader, or the nth of all in a game that shows them all.
   Runs when update_file_pages_menu calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void FoundFile_OpenF2(s32 n) {
    s32 end;
    s32 i;
    s32 *file;
    u8 *bank;
    s32 count;
    s32 from;
    s32 k;

    gUiScreen->pageCount = 0;
    gUiScreen->page = 0;
    gUiScreen->pages = NULL;
    gUiScreen->unk3077 = 0xFF;
    if (D_0076A6B8[0] == 0) {
        return;
    }
    file = (s32 *)D_0024B224;
    bank = (u8 *)file;
    if (file == NULL) {
        return;
    }
    file++;
    if (disabled_feature_query_zero(0x5B) == 0) {
        k = 0;
        for (i = 0; i < gUiScreen->fileCount; i++) {
            if (FlagBank_Test(i) == 1) {
                if (k == n) {
                    gUiScreen->unk3077 = i;
                    break;
                }
                k++;
            }
            file = (s32 *)(bank + file[0]);
        }
    } else {
        for (i = 0; i < n; i++) {
            file = (s32 *)(bank + file[0]);
        }
        gUiScreen->unk3077 = n;
    }
    end = file[0];
    count = file[1];
    from = file[2];
    gUiScreen->pages = file + 3;
    decode_message_text_range(gUiScreen->title, bank, from, file[3]);
    gUiScreen->pageCount = count & 0xFFFF;
    gUiScreen->unk3108 = (count & 0xFFFF0000) >> 16;
    gUiScreen->bankEnd = bank + end;
}

/* FILE 2 ONLY | include > file_reader_found_f2.h */
#ifndef FILE_READER_FOUND_F2_H
#define FILE_READER_FOUND_F2_H

#include "common.h"
#include "inventory_ui_screen.h"

extern s32 D_0076A6B8[];    /* not 0 once the file texts are loaded */
extern u8 *D_0024B224;    /* the file texts: a chain, each file starting with the next one's offset */
extern UiScreen *gUiScreen;

s32 disabled_feature_query_zero();
s32 FlagBank_Test(u32 n);
void decode_message_text_range();

void FileReader_OpenFound(s32 n);

#endif

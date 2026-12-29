/* FILE 2 ONLY | include > init_files_background_f2.h */
#ifndef INIT_FILES_BACKGROUND_F2_H
#define INIT_FILES_BACKGROUND_F2_H

#include "common.h"
#include "files_background.h"

extern FilesBackground *gFilesBackground;
extern u8 *D_0076A6E4[];
extern u32 D_00740490[];
extern u8 D_007405A0[];
extern FileBgPart D_006FF7C0[];
extern f32 D_0024928C;

void *memset(void *, s32, u32);
u8 *append_palette_uploads();
u32 *append_gs_image_upload_dma_packet();
void set_files_background_draw_list(void);
u16 random_number();
f32 flSin(f32);
f32 flCos(f32);

u8 *init_files_background(s32 unused, u8 *img, s32 count, s32 tbp, s32 size);

#endif

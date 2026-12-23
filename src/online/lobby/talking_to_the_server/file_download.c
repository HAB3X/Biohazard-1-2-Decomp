/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > talking to the server > file_download.c */
/* NETWK.BIN: downloading the lobby's files from the server: request
   0x6881 gives each file's size, request 0x6882 its data; the files go one after another into one buffer. */
#include "capcom/lbnet_proto.h"
#include "lobby_talking_to_the_server_decls.h"
#include "lobby_talking_to_the_server_types.h"

/* One file of the list that answers request 0x6881. */

/* Starts the job that gets the list of files and downloads them one after another to base, reporting to cb; -1 while it
   is already going on.
   File 1 JP/US + File 2 only. */
s32 async_request_begin(s32 base, void (*cb)()) {
    if (CnetSys_w.burst[11].state == 0) {
        gDownloadBase[0] = base;
        gDlFileCount[0] = 0;
        memset(gDlFiles, 0, 0x180);
        CnetSys_w.burst[11].cb = cb;
        CnetSys_w.burst[11].state = 1;
        CnetSys_w.burst[11].run = Download_RunJob;
        CnetSys_w.burst[11].x21 = 0;
        return 0;
    }
    return -1;
}

/* The files of the download: how many and their list.
   File 1 JP/US + File 2 only. */
s32 cnLBS_Get_FileDownloadInfo(u8 *count, u8 **list) {
    *count = gDlFileCount[0];
    *list = (u8 *)gDlFiles;
    return 0;
}

/* Asks for the list of files (request 0x6881); done gets the reply. Returns the request's slot, -1 if none is free.
   File 1 JP/US + File 2 only. */
// src: MH1 0x005AD7E0 (the same code as cnLBS_LogoutLobbyServer, other symbols)
int Download_RequestFileList(void (*done)()) {
    int slot = __cnetSub_Set_BgProcess(1, 0, done);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = Lbs_RequestFileList();
        return slot;
    }
    return -1;
}

/* The answer to request 0x6881: the size of each file. Each goes right after the one before.
   File 1 JP/US + File 2 only. */
void read_file_sizes_answer(void) {
    s32 i;
    NetPiece *file = gDlFiles;
    u8 count;

    if (CnetSys_w.rres == 0) {
        s32 r;
        u32 base;
        u32 size;

        r = GetRecvData8(&count, recv_work);
        gDlFileCount[0] = count;
        for (i = 0; i < count; file++, i++) {
            r = GetRecvData32(file, r);
        }
        base = gDownloadBase[0];
        file = gDlFiles;
        size = 0;
        for (i = 0; i < count; i++, file++) {
            file->base = base + size;
            base = file->base;
            size = file->size;
        }
    }
    _cnet_Return_CallBack(0);
}

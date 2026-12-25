/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > talking to the server > file_download.c */
/* NETWK.BIN: downloading the lobby's files from the server: request
   0x6881 gives each file's size, request 0x6882 its data; the files go one after another into one buffer.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
#include "capcom/lbnet_proto.h"
#include "lobby_talking_to_the_server_decls.h"
#include "lobby_talking_to_the_server_types.h"

/* async_request_begin: starts downloading the lobby's files from the server.

   The download runs in the background, a little each frame: first the list of files and their sizes (server request
   0x6881), then each file's data (0x6882), one after another into one block of memory. In: base, where the block
   starts; cb, the function to call when it is over. Out: 0 when started; -1 when a download is already going.
   Name: worked out from what it does (first given by the PAL server project's labels).

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 async_request_begin(s32 base, void (*cb)()) {
    /* The download uses background job 11 (one of the lobby connection's burst jobs, which run a little each
       frame). Free: note where the block starts, empty the list of files (0x180 bytes), and start the job with its
       step function (Download_RunJob); x21, a value of the job not named yet, starts at 0. */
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

/* cnLBS_Get_FileDownloadInfo: gives the downloaded files: how many, and the list saying where each one is and its
   size. In: count and list, where to put the two answers. Out: always 0.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 cnLBS_Get_FileDownloadInfo(u8 *count, u8 **list) {
    *count = gDlFileCount[0];
    *list = (u8 *)gDlFiles;
    return 0;
}

/* Download_RequestFileList: asks the lobby server for the list of files to download (server request 0x6881). In:
   done, the function to call when the server answers. Out: the request's slot number, or -1 when every slot is taken
   and nothing was sent.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005AD7E0 (Monster Hunter's cnLBS_LogoutLobbyServer has the same code, sending another request)
int Download_RequestFileList(void (*done)()) {
    int slot = __cnetSub_Set_BgProcess(1, 0, done);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = Lbs_RequestFileList();
        return slot;
    }
    return -1;
}

/* read_file_sizes_answer: takes the server's answer to "which files are there?": how many, and each one's size. It
   then works out where each file will go in the download's block of memory: each starts where the one before ends.
   Last, it calls the function that was waiting for the answer.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void read_file_sizes_answer(void) {
    s32 i;
    NetPiece *file = gDlFiles;
    u8 count;

    if (CnetSys_w.rres == 0) {
        s32 r;
        u32 base;
        u32 size;

        /* How many files, then only each file's size (four bytes each), into the file list. */
        r = GetRecvData8(&count, recv_work);
        gDlFileCount[0] = count;
        for (i = 0; i < count; file++, i++) {
            r = GetRecvData32(file, r);
        }
        /* Give each file its place in the block: one after another from the block's start. */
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

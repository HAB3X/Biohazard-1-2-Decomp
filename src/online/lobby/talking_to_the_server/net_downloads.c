/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > talking to the server > net_downloads.c */
/* NETWK.BIN (the online program): downloading files from the lobby server. The download job asks for the list of files,
   then asks for each file 0x200 bytes (512) at a time and puts each part in its place as it arrives. Start at
   Download_RunJob.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/net_downloads.c.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
#include "capcom/lbnet_proto.h"
#include "netwk_front.h"
#include "netwk_ver.h"
#include "lobby_talking_to_the_server_types.h"
#include "net_downloads_decls.h"
#include "lobby_talking_to_the_server_decls.h"

/* One file of the list that answers request 0x6881. */

/* A view of the files at gDlFiles from the start of the lobby work. */
typedef struct {
    u8 unk0[BY_GAME(0x3C068, 0x3676C)];
    NetPiece piece[1];
} NetPieceTable;

int __cnet_SendReq_DlData(u8 file, int off, int n); /* the definition takes int */

/* Asks the server for n bytes of one file (by its number in the server's list), starting off bytes into it (command
   0x6882); done hears the answer. Gives back the number of the waiting request, or -1 when all 128 are in use and
   nothing was sent. Runs each frame the download job asks for the next part (Download_RunJob).
   Name: worked out from what it does, in the form of Capcom's names for its other requests.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x007018F0
int cnLBS_Read_DlData(u8 file, int off, int n, void (*done)()) {
    int slot = __cnetSub_Set_BgProcess(1, 0, done);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendReq_DlData(file, off, n);
        return slot;
    }
    return -1;
}

/* The server's answer to request 0x6882 (a part of a file): reads which file, where in it and how long the part is,
   copies the part to its place in the file's memory and adds its length to the bytes got. It also keeps the file's
   number, the part's place and its length (D_00687898, D_0068789C, D_006878A0; nothing we have found reads them).
   Runs when the answer arrives (the lobby's table of message readers calls it).
   Name: worked out from what it does, in the form of Capcom's names for its other requests.

   Code note: the file table is reached through CnetSys_w; by its own address the code is three instructions shorter
   than the original.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void _cnet_RecvFromLbs_AnswerDlData(void) {
    u8 file;
    u32 off;
    u32 len;

    /* Only an answer with no error carries a part. */
    if (CnetSys_w.rres == 0) {
        int r;
        NetPiece *piece;
        u32 dst;

        r = GetRecvData8(&file, recv_work);
        r = GetRecvData32(&off, r);
        r = GetRecvData32(&len, r);
        piece = &((NetPieceTable *)&CnetSys_w)->piece[file];
        dst = piece->base + off;
        piece->got += len;
        GetRecvDataOption3(dst, (u16)len, r);
        D_00687898[0] = file;
        D_0068789C[0] = off;
        D_006878A0[0] = len;
    }
    _cnet_Return_CallBack(0);
}

/* Runs when the answer to the file list request arrives: tells the download job the list is in (1), so it goes on to
   the files, or that the request failed (2).
   Name: worked out from what it does, in the form of Capcom's names for its other requests.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void __cnet_CallBack_Result_DlFileList(CNET_RES res) {
    if (res.val == 0) {
        CnetSys_w.burst[11].res = 1;
        return;
    }
    CnetSys_w.burst[11].res = 2;
}

/* Hears the answer to one part of a download: counts the part for the download job, or sets the count to 100 when it
   failed (a mark well past any file's count of parts; the job itself waits on the bytes received, not on this count).
   Runs when that answer arrives.
   Name: worked out from what it does, in the form of Capcom's names for its other requests.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void __cnet_CallBack_Result_DlData(NetResult res) {
    if (res.val == 0) {
        CnetSys_w.burst[11].res++;
    } else {
        CnetSys_w.burst[11].res = 100;
    }
}

/* The download job (burst job 11), one step each frame (30 a second) while it runs: asks for the list of files, then
   each file 0x200 bytes (512) at a time, one request a frame while a waiting-request place is free, and waits until all
   of a file has arrived before it starts the next. When all are in it tells the code that started it 0, or -1 when the
   list could not be had. Runs after async_request_begin starts it, once the login finishes. The job keeps the file it
   is on (a08) and the place in it where the next part starts, in bytes (a0C); its step is x21.
   Step map: 0 ask for the list; 1 wait for it (no files: 4; failed: 5); 2 ask for the next part; 3 wait until the file
   is complete, then the next file (2) or done (4); 4 answer 0; 5 answer -1.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Download_RunJob(int slot) {
    CNET_RES res;
    CNET_BURST *job = &CnetSys_w.burst[11];
    u32 file;
    s32 off;

    if (job->state != 0) {
        switch (job->x21) {
        case 0:
            /* Step 0: clear the job and the file list (0x180 bytes), then ask for the list. */
            job->x21++;
            job->a08 = 0;
            job->a0C = 0;
            job->res = 0;
            job->cnt = 0;
            gDlFileCount[0] = 0;
            memset(gDlFiles, 0, 0x180);
            Download_RequestFileList(__cnet_CallBack_Result_DlFileList);
            break;
        case 1:
            /* Step 1: wait for the list. No files to get: done; failed: step 5. */
            if (job->res == 1) {
                job->res = 0;
                if (gDlFileCount[0] == 0) {
#ifdef VERSION_F1_US    /* US File 1 ends the job as an error when the list is empty */
                job->x21 = 5;
#else
                    job->x21 = 4;
#endif
                } else {
                    job->x21++;
                }
            } else if (job->res == 2) {
                job->x21 = 5;
            }
            break;
        case 2:
            /* Step 2: ask for the next 512 bytes of this file; after its last part, wait for it in step 3. */
            job->res = 0;
            file = job->a08;
            off = job->a0C;
            if (__cnetSub_Get_RestBgWork() > 0) {
                cnLBS_Read_DlData(file, off, 0x200, __cnet_CallBack_Result_DlData);
                job->a0C += 0x200;
                if (off + 0x200 >= gDlFiles[file].size) {
                    job->x21++;
                }
            }
            break;
        case 3:
            /* Step 3: once all of this file is in, start the next file, or finish when it was the last. */
            file = job->a08;
            if (gDlFiles[file].size <= gDlFiles[file].got) {
                file++;
                if (gDlFileCount[0] > file) {
                    job->a08 = file;
                    job->a0C = 0;
                    job->x21 = 2;
                } else {
                    job->x21++;
                }
            }
            break;
        case 4:
            /* Step 4: all files are in: stop the job and answer 0. */
            res.val = 0;
            job->state = 0;
            job->x21 = 0;
            job->cb(res, &res);
            break;
        case 5:
            /* Step 5: the list could not be had: stop the job and answer -1. */
            res.val = -1;
            job->state = 0;
            job->x21 = 0;
            job->cb(res, &res);
            break;
        }
    }
}

/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > talking to the server > net_downloads.c */
/* NETWK.BIN: downloading files from the lobby server: the request for each part of a file, its answer, and the
 * download job's callbacks for the file list and for each part.
 * Start at __cnet_CallBack_Result_DlFileList, the answer that starts the downloads.
 *
 * From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/net_downloads.c. */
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

/* Asks for n bytes of a file from off on (request 0x6882); done gets the reply. Returns the request's slot, -1 if none
   is free.
   File 1 JP/US + File 2 only. */
// src: MH2 0x007018F0
int cnLBS_Read_DlData(u8 file, int off, int n, void (*done)()) {
    int slot = __cnetSub_Set_BgProcess(1, 0, done);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendReq_DlData(file, off, n);
        return slot;
    }
    return -1;
}

/* The answer to request 0x6882: puts the part of the file in its place and counts it.
   match: the table is reached from CnetSys_w; by its own address the code is three instructions shorter.
   File 1 JP/US + File 2 only. */
void _cnet_RecvFromLbs_AnswerDlData(void) {
    u8 file;
    u32 off;
    u32 len;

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

/* The answer to the request for the list of files to download: tells the download job the list has arrived (1), so it
   goes on to download the files, or that the request failed (2).
   File 1 JP/US + File 2 only. */
void __cnet_CallBack_Result_DlFileList(CNET_RES res) {
    if (res.val == 0) {
        CnetSys_w.burst[11].res = 1;
        return;
    }
    CnetSys_w.burst[11].res = 2;
}

/* The answer to one part of a file being downloaded: counts the part, or sets the count to 100 when it failed.
   File 1 JP/US + File 2 only. */
void __cnet_CallBack_Result_DlData(NetResult res) {
    if (res.val == 0) {
        CnetSys_w.burst[11].res++;
    } else {
        CnetSys_w.burst[11].res = 100;
    }
}

/* The download job, a step a frame while it runs: asks for the list of files, then each file 0x200 bytes at a time
   (waiting until every part of a file has arrived before the next), and reports 0 to its callback when all are in,
   -1 when the list could not be had.
   File 1 JP/US + File 2 only. */
void Download_RunJob(int slot) {
    CNET_RES res;
    CNET_BURST *job = &CnetSys_w.burst[11];
    u32 file;
    s32 off;

    if (job->state != 0) {
        switch (job->x21) {
        case 0:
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
            if (job->res == 1) {
                job->res = 0;
                if (gDlFileCount[0] == 0) {
                    job->x21 = 4;
                } else {
                    job->x21++;
                }
            } else if (job->res == 2) {
                job->x21 = 5;
            }
            break;
        case 2:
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
            res.val = 0;
            job->state = 0;
            job->x21 = 0;
            job->cb(res, &res);
            break;
        case 5:
            res.val = -1;
            job->state = 0;
            job->x21 = 0;
            job->cb(res, &res);
            break;
        }
    }
}

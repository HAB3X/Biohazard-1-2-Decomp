// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > eeloadfile_scan.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/eeloadfile.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names; where Outbreak's name
   differs, a #define line near the top swaps it in. The donor file's other parts are only declared here (named, without
   their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/sif.h"
#include "sdk/sifdev.h"
#include "sdk/libkernl.h"
#include "cri/string_2.h"
/* The driver loader's numbers: its service number on the second processor, its requests, the room for a file name and
   for the driver's text (252 bytes each), and the answers for "could not connect", "the request failed" and "wrong
   loader version". Every answer the loader sends back is 8 bytes: two whole numbers (the result and the driver's own
   answer). */
#define LF_SERVER 0x80000006
#define LF_LOAD_MODULE_BUFFER 6
#define LF_STOP_MODULE 7
#define LF_VERSION 255
#define LF_PATH_MAX 252
#define LF_ARG_MAX 252
#define LF_ERR_BIND 0xFFFF0000
#define LF_ERR_RPC 0xFFFEFFFF
#define LF_ERR_VERSION 0xFFFEFFFC

typedef struct {
    int result;
    int modres;
    char path[LF_PATH_MAX];
    char args[LF_ARG_MAX];
} LfModuleRequest;

typedef struct {
    char bytes[LF_ARG_MAX];
} LfArgs;

typedef struct {
    char text[4];
} LfVersion;

typedef union {
    unsigned char b;
    unsigned short h;
    unsigned int w;
} LfWord;

typedef struct {
    LfWord addr;
    int type;
    LfWord value;
    int pad[5];
} LfAddrRequest;

typedef union {
    LfModuleRequest module;
    LfAddrRequest addr;
} LfSendData;

extern int _bind_check;

extern LfSendData _lf_senddata;

extern sceSifClientData _lf_cd;

extern LfVersion _lfversion;

/* Connects to the driver loader on the second processor, the first time it is needed. Out: 0 when connected, a
   negative number on failure. Every loader request in eeloadfile.c and this file calls it first.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/eeloadfile.c _lf_bind
int _lf_bind(void)  {
    int i;
    /* Only the first call does anything. */
    if (_bind_check < 0) {
        while (1) {
            /* Ask to connect. If the loader is not up yet, wait a moment and ask again. */
            if (sceSifBindRpc(&_lf_cd, LF_SERVER, 0) < 0) {
                return -1;
            }
            if (_lf_cd.serve != 0) {
                /* Connected: remember that, and ask the loader its version. */
                _bind_check = 0;
                if (sceSifCallRpc(&_lf_cd, LF_VERSION, 0, 0, 0, &_lf_senddata, 4, 0, 0) < 0) {
                    return LF_ERR_RPC;
                }
                _lfversion = *(LfVersion *)&_lf_senddata;
                return 0;
            }
            i = 0x100000; /* about a million empty rounds: a short pause */
            while (i--);
        }
    }
    return 0;
}

int _lf_version(void);

/* Does the work of sceSifLoadModuleBuffer: asks the driver loader to start a driver from a copy in the second
   processor's memory.
   In: `addr`, the copy; `arglen`, `args`, text for the driver; `modres`, where to report what its start-up returned.
   Out: the driver's number, or a negative number. sceSifLoadModuleBuffer, sceSifLoadStartModuleBuffer and
   sceSifLoadFileReset call it.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/eeloadfile.c _sceSifLoadModuleBuffer
int _sceSifLoadModuleBuffer(void *addr, int arglen, const char *args, int *modres)  {
    int result;
    /* Step 1. Connect to the loader if not yet connected, and check its version. */
    if (_lf_bind() < 0) {
        return LF_ERR_BIND;
    }
    if (_lf_version() != 0) {
        return LF_ERR_VERSION;
    }
    /* Step 2. Put the copy's address and the text in the request. Text longer than the room is cut. */
    _lf_senddata.module.result = (int)addr;
    if (args != 0) {
        if (arglen > LF_ARG_MAX) {
            *(LfArgs *)_lf_senddata.module.args = *(const LfArgs *)args;
            _lf_senddata.module.modres = LF_ARG_MAX;
        } else {
            memcpy(_lf_senddata.module.args, args, arglen);
            _lf_senddata.module.modres = arglen;
        }
    } else {
        _lf_senddata.module.modres = 0;
    }
    /* Step 3. Send the request and wait for the 8-byte answer. */
    if (sceSifCallRpc(&_lf_cd, LF_LOAD_MODULE_BUFFER, 0, &_lf_senddata, sizeof(LfModuleRequest), &_lf_senddata, 8, 0, 0) < 0) {
        return LF_ERR_RPC;
    }
    /* Step 4. Report the driver's number and what its start-up returned. */
    result = _lf_senddata.module.result;
    *modres = _lf_senddata.module.modres;
    return result;
}

/* Stops a running driver on the second processor.
   In: `modid`, the driver's number; `arglen`, `args`, text handed to the driver's own stop code; `modres`, where to
   report what that code returned. Out: the loader's answer, or a negative number. The game calls it to unload a
   driver it no longer needs (network_modules.c, settings_files.c).
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/eeloadfile.c sceSifStopModule
int sceSifStopModule(int modid, int arglen, const char *args, int *modres)  {
    int result;
    /* Step 1. Connect to the loader if not yet connected, and check its version. */
    if (_lf_bind() < 0) {
        return LF_ERR_BIND;
    }
    if (_lf_version() != 0) {
        return LF_ERR_VERSION;
    }
    /* Step 2. Put the driver's number and the text in the request. Text longer than the room is cut. */
    _lf_senddata.module.result = modid;
    if (args != 0) {
        if (arglen > LF_ARG_MAX) {
            *(LfArgs *)_lf_senddata.module.args = *(const LfArgs *)args;
            _lf_senddata.module.modres = LF_ARG_MAX;
        } else {
            memcpy(_lf_senddata.module.args, args, arglen);
            _lf_senddata.module.modres = arglen;
        }
    } else {
        _lf_senddata.module.modres = 0;
    }
    /* Step 3. Send the request and wait for the 8-byte answer. */
    if (sceSifCallRpc(&_lf_cd, LF_STOP_MODULE, 0, &_lf_senddata, sizeof(LfModuleRequest), &_lf_senddata, 8, 0, 0) < 0) {
        return LF_ERR_RPC;
    }
    /* Step 4. Report the answer and what the stop routine returned. */
    result = _lf_senddata.module.result;
    *modres = _lf_senddata.module.modres;
    return result;
}

/* Does the work of sceSifLoadModule: asks the driver loader to read a driver from a file and start it.
   In: `path`, the file; `arglen`, `args`, text for the driver; `modres`, where to report what its start-up returned;
   `cmd`, which loader request to use. Out: the driver's number, or a negative number. sceSifLoadModule,
   sceSifLoadStartModule and sceSifLoadStartModuleBuffer call it.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/eeloadfile.c _sceSifLoadModule
int _sceSifLoadModule(const char *path, int arglen, const char *args, int *modres, int cmd)  {
    int result;
    /* Step 1. Connect to the loader if not yet connected, and check its version. */
    if (_lf_bind() < 0) {
        return LF_ERR_BIND;
    }
    if (_lf_version() != 0) {
        return LF_ERR_VERSION;
    }
    /* Step 2. Copy the file name into the request, cut to the room there is. */
    strncpy(_lf_senddata.module.path, path, LF_PATH_MAX);
    _lf_senddata.module.path[LF_PATH_MAX - 1] = 0;
    /* Step 3. Add the text for the driver. Text longer than the room is cut; no text is sent as empty. */
    if (args != 0) {
        if (arglen > LF_ARG_MAX) {
            *(LfArgs *)_lf_senddata.module.args = *(const LfArgs *)args;
            _lf_senddata.module.result = LF_ARG_MAX;
        } else {
            memcpy(_lf_senddata.module.args, args, arglen);
            _lf_senddata.module.result = arglen;
        }
    } else {
        _lf_senddata.module.args[0] = 0;
        _lf_senddata.module.result = 0;
    }
    /* Step 4. Send the request and wait for the 8-byte answer. */
    if (sceSifCallRpc(&_lf_cd, cmd, 0, &_lf_senddata, sizeof(LfModuleRequest), &_lf_senddata, 8, 0, 0) < 0) {
        return LF_ERR_RPC;
    }
    /* Step 5. Report the driver's number and what its start-up returned. */
    result = _lf_senddata.module.result;
    *modres = _lf_senddata.module.modres;
    return result;
}

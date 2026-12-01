// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/eeloadfile.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/sony/sif.h"
#include "dw4/sony/sifdev.h"
#include "dw4/sony/libkernl.h"
#include "dw4/string.h"

#define LF_SERVER 0x80000006

#define LF_SET_ADDR 2
#define LF_GET_ADDR 3
#define LF_LOAD_MODULE_BUFFER 6
#define LF_STOP_MODULE 7
#define LF_UNLOAD_MODULE 8
#define LF_SEARCH_MODULE_BY_NAME 9
#define LF_SEARCH_MODULE_BY_ADDRESS 10
#define LF_VERSION 255

#define LF_LOAD_MODULE 0
#define LF_LOAD_ELF 1

#define LF_PATH_MAX 252
#define LF_ARG_MAX 252

#define LF_ERR_BIND 0xFFFF0000
#define LF_ERR_RPC 0xFFFEFFFF
#define LF_ERR_TYPE 0xFFFEFFFE
#define LF_ERR_LOAD 0xFFFEFFFD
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

extern char *_lfwildcard;
extern LfSendData _lf_senddata;
extern sceSifClientData _lf_cd;
extern LfVersion _lfversion;


// src: DW4 src/sony/libkernl/eeloadfile.c _lf_bind
int _lf_bind(void) {
    int i;
    if (_bind_check < 0) {
        while (1) {
            if (sceSifBindRpc(&_lf_cd, LF_SERVER, 0) < 0) {
                return -1;
            }
            if (_lf_cd.serve != 0) {
                _bind_check = 0;
                if (sceSifCallRpc(&_lf_cd, LF_VERSION, 0, 0, 0, &_lf_senddata, 4, 0, 0) < 0) {
                    return LF_ERR_RPC;
                }
                _lfversion = *(LfVersion *)&_lf_senddata;
                return 0;
            }
            i = 0x100000;
            while (i--);
        }
    }
    return 0;
}

int _lf_version(void);

int sceSifLoadFileReset(void);


// src: DW4 src/sony/libkernl/eeloadfile.c _sceSifLoadModuleBuffer
int _sceSifLoadModuleBuffer(void *addr, int arglen, const char *args, int *modres) {
    int result;
    if (_lf_bind() < 0) {
        return LF_ERR_BIND;
    }
    if (_lf_version() != 0) {
        return LF_ERR_VERSION;
    }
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
    if (sceSifCallRpc(&_lf_cd, LF_LOAD_MODULE_BUFFER, 0, &_lf_senddata, sizeof(LfModuleRequest), &_lf_senddata, 8, 0, 0) < 0) {
        return LF_ERR_RPC;
    }
    result = _lf_senddata.module.result;
    *modres = _lf_senddata.module.modres;
    return result;
}


// src: DW4 src/sony/libkernl/eeloadfile.c sceSifStopModule
int sceSifStopModule(int modid, int arglen, const char *args, int *modres) {
    int result;
    if (_lf_bind() < 0) {
        return LF_ERR_BIND;
    }
    if (_lf_version() != 0) {
        return LF_ERR_VERSION;
    }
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
    if (sceSifCallRpc(&_lf_cd, LF_STOP_MODULE, 0, &_lf_senddata, sizeof(LfModuleRequest), &_lf_senddata, 8, 0, 0) < 0) {
        return LF_ERR_RPC;
    }
    result = _lf_senddata.module.result;
    *modres = _lf_senddata.module.modres;
    return result;
}

int sceSifUnloadModule(int modid);

int sceSifSearchModuleByName(const char *name);

int sceSifSearchModuleByAddress(const void *addr);

int sceSifLoadModuleBuffer(void *addr, int arglen, const char *args);

int sceSifLoadStartModuleBuffer(void *addr, int arglen, const char *args, int *modres);


// src: DW4 src/sony/libkernl/eeloadfile.c _sceSifLoadModule
int _sceSifLoadModule(const char *path, int arglen, const char *args, int *modres, int cmd) {
    int result;
    if (_lf_bind() < 0) {
        return LF_ERR_BIND;
    }
    if (_lf_version() != 0) {
        return LF_ERR_VERSION;
    }
    strncpy(_lf_senddata.module.path, path, LF_PATH_MAX);
    _lf_senddata.module.path[LF_PATH_MAX - 1] = 0;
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
    if (sceSifCallRpc(&_lf_cd, cmd, 0, &_lf_senddata, sizeof(LfModuleRequest), &_lf_senddata, 8, 0, 0) < 0) {
        return LF_ERR_RPC;
    }
    result = _lf_senddata.module.result;
    *modres = _lf_senddata.module.modres;
    return result;
}

int sceSifLoadModule(const char *path, int arglen, const char *args);

int sceSifLoadStartModule(const char *path, int arglen, const char *args, int *modres);

typedef struct {
    int epc;
    int gp;
} LfElfData;

int _sceSifLoadElfPart(const char *path, const char *section, LfElfData *data, int cmd);

int sceSifLoadElfPart(const char *path, const char *section, LfElfData *data);

int sceSifLoadElf(const char *path, LfElfData *data);

int sceSifGetIopAddr(unsigned int addr, void *value, unsigned int type);

int sceSifSetIopAddr(unsigned int addr, void *value, int type);

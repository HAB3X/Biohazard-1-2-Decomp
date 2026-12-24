// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > eeloadfile.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/eeloadfile.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   Games: Both games. Versions: Japanese. */

#define __ps2_klibinfo__ D_001EC2A0
#include "sdk/sif.h"
#include "sdk/sifdev.h"
#include "sdk/libkernl.h"
#include "cri/string_2.h"
#define LF_SET_ADDR 2
#define LF_GET_ADDR 3
#define LF_UNLOAD_MODULE 8
#define LF_SEARCH_MODULE_BY_NAME 9
#define LF_SEARCH_MODULE_BY_ADDRESS 10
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

int _lf_bind(void);

/* Nonzero when loadfile's version differs from libkernl's and neither is the wildcard.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/eeloadfile.c _lf_version
int _lf_version(void)  {
    char *expected = &__ps2_klibinfo__[12];
    char *version = _lfversion.text;
    int result = 0;
    if (memcmp(version, expected, 4) != 0 && memcmp(version, _lfwildcard, 4) != 0) {
        result = memcmp(expected, _lfwildcard, 4) != 0;
    }
    return result;
}

/* Makes the module loader forget its connection to the IOP, so that it connects afresh after the IOP has been
   restarted. Out: 0.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/eeloadfile.c sceSifLoadFileReset
int sceSifLoadFileReset(void)  {
    _bind_check = -1;
    memset(&_lfversion, 0, 4);
    return 0;
}

int _sceSifLoadModuleBuffer(void *addr, int arglen, const char *args, int *modres);

/* Removes a driver module from the IOP. In: `modid`, the module's number. Out: the result, or a negative error when
   the loader service could not be reached.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/eeloadfile.c sceSifUnloadModule
int sceSifUnloadModule(int modid)  {
    if (_lf_bind() < 0) {
        return LF_ERR_BIND;
    }
    if (_lf_version() != 0) {
        return LF_ERR_VERSION;
    }
    _lf_senddata.module.result = modid;
    if (sceSifCallRpc(&_lf_cd, LF_UNLOAD_MODULE, 0, &_lf_senddata, 4, &_lf_senddata, 4, 0, 0) < 0) {
        return LF_ERR_RPC;
    }
    return _lf_senddata.module.result;
}

/* Finds a driver module loaded on the IOP by its name. Out: its number, or a negative error.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/eeloadfile.c sceSifSearchModuleByName
int sceSifSearchModuleByName(const char *name)  {
    if (_lf_bind() < 0) {
        return LF_ERR_BIND;
    }
    if (_lf_version() != 0) {
        return LF_ERR_VERSION;
    }
    strncpy(_lf_senddata.module.path, name, LF_PATH_MAX);
    _lf_senddata.module.path[LF_PATH_MAX - 1] = 0;
    if (sceSifCallRpc(&_lf_cd, LF_SEARCH_MODULE_BY_NAME, 0, &_lf_senddata, sizeof(LfModuleRequest), &_lf_senddata, 4, 0, 0) < 0) {
        return LF_ERR_RPC;
    }
    return _lf_senddata.module.result;
}

/* Finds which driver module on the IOP owns a memory address. Out: its number, or a negative error.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/eeloadfile.c sceSifSearchModuleByAddress
int sceSifSearchModuleByAddress(const void *addr)  {
    if (_lf_bind() < 0) {
        return LF_ERR_BIND;
    }
    if (_lf_version() != 0) {
        return LF_ERR_VERSION;
    }
    _lf_senddata.module.result = (int)addr;
    if (sceSifCallRpc(&_lf_cd, LF_SEARCH_MODULE_BY_ADDRESS, 0, &_lf_senddata, 4, &_lf_senddata, 4, 0, 0) < 0) {
        return LF_ERR_RPC;
    }
    return _lf_senddata.module.result;
}

/* Loads and starts a driver module on the IOP from a copy already in IOP memory. Out: the module's number, or a
   negative error.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/eeloadfile.c sceSifLoadModuleBuffer
int sceSifLoadModuleBuffer(void *addr, int arglen, const char *args)  {
    int modres;
    return _sceSifLoadModuleBuffer(addr, arglen, args, &modres);
}

/* As sceSifLoadModuleBuffer, and also gives back the value the module's start-up returned, in `modres`.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/eeloadfile.c sceSifLoadStartModuleBuffer
int sceSifLoadStartModuleBuffer(void *addr, int arglen, const char *args, int *modres)  {
    return _sceSifLoadModuleBuffer(addr, arglen, args, modres);
}

int _sceSifLoadModule(const char *path, int arglen, const char *args, int *modres, int cmd);

/* Loads and starts a driver module on the IOP from a file. The game does this at start-up for each driver it needs
   (sound, controllers, memory cards, network). In: `path`, the file; `arglen`, `args`, text handed to the module.
   Out: the module's number, or a negative error.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/eeloadfile.c sceSifLoadModule
int sceSifLoadModule(const char *path, int arglen, const char *args)  {
    int modres;
    return _sceSifLoadModule(path, arglen, args, &modres, LF_LOAD_MODULE);
}

/* As sceSifLoadModule, and also gives back the value the module's start-up returned, in `modres`.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/eeloadfile.c sceSifLoadStartModule
int sceSifLoadStartModule(const char *path, int arglen, const char *args, int *modres)  {
    return _sceSifLoadModule(path, arglen, args, modres, LF_LOAD_MODULE);
}

typedef struct {
    int epc;
    int gp;
} LfElfData;

/* Asks the IOP to load one section of a program file into main memory. In: `path`, the file; `section`, the
   section's name; `data`, where to put the start address and $gp it reports; `cmd`, which loader command. Out: 0, or
   a negative error.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/eeloadfile.c _sceSifLoadElfPart
int _sceSifLoadElfPart(const char *path, const char *section, LfElfData *data, int cmd)  {
    if (_lf_bind() < 0) {
        return LF_ERR_BIND;
    }
    if (_lf_version() != 0) {
        return LF_ERR_VERSION;
    }
    strncpy(_lf_senddata.module.path, path, LF_PATH_MAX);
    _lf_senddata.module.path[LF_PATH_MAX - 1] = 0;
    strncpy(_lf_senddata.module.args, section, LF_ARG_MAX);
    _lf_senddata.module.args[LF_ARG_MAX - 1] = 0;
    if (sceSifCallRpc(&_lf_cd, cmd, 0, &_lf_senddata, sizeof(LfModuleRequest), &_lf_senddata, 16, 0, 0) < 0) {
        return LF_ERR_RPC;
    }
    if (_lf_senddata.module.result == 0) {
        return LF_ERR_LOAD;
    }
    data->epc = _lf_senddata.module.result;
    data->gp = _lf_senddata.module.modres;
    return 0;
}

/* Loads one named section of a program file into main memory. Out: 0, or a negative error.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/eeloadfile.c sceSifLoadElfPart
int sceSifLoadElfPart(const char *path, const char *section, LfElfData *data)  {
    return _sceSifLoadElfPart(path, section, data, LF_LOAD_ELF);
}

extern char D_0021A818[];

/* Loads a whole program file into main memory through the IOP's loader. In: `path`, the file; `data`, where to put
   its start address and $gp. Out: 0, or a negative error.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/eeloadfile.c sceSifLoadElf
int sceSifLoadElf(const char *path, LfElfData *data)  {
    return _sceSifLoadElfPart(path, D_0021A818 /* "all" */, data, LF_LOAD_ELF);
}

/* Reads one value (a byte, two bytes or four) from the IOP's memory, which the main processor cannot reach directly.
   In: `addr`, where; `value`, where to put it; `type`, 0, 1 or 2 for the size. Out: 0, or a negative error.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/eeloadfile.c sceSifGetIopAddr
int sceSifGetIopAddr(unsigned int addr, void *value, unsigned int type)  {
    if (_lf_bind() < 0) {
        return LF_ERR_BIND;
    }
    if (type >= 3) {
        return LF_ERR_TYPE;
    }
    _lf_senddata.addr.addr.w = addr;
    _lf_senddata.addr.type = type;
    if (sceSifCallRpc(&_lf_cd, LF_GET_ADDR, 0, &_lf_senddata, sizeof(LfAddrRequest), &_lf_senddata, sizeof(LfAddrRequest), 0, 0) < 0) {
        return LF_ERR_RPC;
    }
    if (type == 0) {
        *(unsigned char *)value = _lf_senddata.addr.addr.b;
    } else if (type == 1) {
        *(unsigned short *)value = _lf_senddata.addr.addr.h;
    } else if (type == 2) {
        *(unsigned int *)value = _lf_senddata.addr.addr.w;
    } else {
        return LF_ERR_TYPE;
    }
    return 0;
}

/* Writes one value (a byte, two bytes or four) into the IOP's memory. In: `addr`, where; `value`, the value; `type`,
   its size. Out: 0, or a negative error.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/eeloadfile.c sceSifSetIopAddr
int sceSifSetIopAddr(unsigned int addr, void *value, int type)  {
    if (_lf_bind() < 0) {
        return LF_ERR_BIND;
    }
    _lf_senddata.addr.addr.w = addr;
    _lf_senddata.addr.type = type;
    if (type == 0) {
        _lf_senddata.addr.value.b = *(unsigned char *)value;
    } else if (type == 1) {
        _lf_senddata.addr.value.h = *(unsigned short *)value;
    } else if (type == 2) {
        _lf_senddata.addr.value.w = *(unsigned int *)value;
    } else {
        return LF_ERR_TYPE;
    }
    if (sceSifCallRpc(&_lf_cd, LF_SET_ADDR, 0, &_lf_senddata, sizeof(LfAddrRequest), &_lf_senddata, 16, 0, 0) < 0) {
        return LF_ERR_RPC;
    }
    return 0;
}

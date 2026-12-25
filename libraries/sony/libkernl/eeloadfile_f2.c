// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libkernl > eeloadfile_f2.c */
/* Sony's kernel library (libkernl): modules on the sound processor and loading programs.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission):
   src/sony/libkernl/eeloadfile.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define __ps2_klibinfo__ D_001F0320
#include "sdk/sif.h"
#include "sdk/libkernl.h"
#include "cri/string_2.h"
#define LF_UNLOAD_MODULE 8
#define LF_SEARCH_MODULE_BY_NAME 9
#define LF_SEARCH_MODULE_BY_ADDRESS 10
#define LF_LOAD_ELF 1
#define LF_PATH_MAX 252
#define LF_ARG_MAX 252
/* The loader errors (LF_ERR_ numbers): BIND, the loader on the second processor could not be reached; RPC, a
   request could not be sent; LOAD, the file did not load; VERSION, the loader is another
   version. */
#define LF_ERR_BIND 0xFFFF0000
#define LF_ERR_RPC 0xFFFEFFFF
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

typedef struct {
    int epc;
    int gp;
} LfElfData;

extern char *_lfwildcard;
extern LfSendData _lf_senddata;
extern sceSifClientData _lf_cd;
extern LfVersion _lfversion;
extern char D_00221418[];

int _lf_bind(void);

/* Checks that the driver loader on the second processor is the version this library was built for. Out: 0 when they
   match or either side accepts any version; non-zero when they differ.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/eeloadfile.c _lf_version
int _lf_version(void) {
    /* Compare the loader's four version letters with the library's own; a set "any version" marker on either side also
       passes. */
    /* The library's version letters sit 12 bytes into the kernel library's information text (__ps2_klibinfo__). */
    char *expected = &__ps2_klibinfo__[12];
    char *version = _lfversion.text;
    int result = 0;
    if (memcmp(version, expected, 4) != 0 && memcmp(version, _lfwildcard, 4) != 0) {
        result = memcmp(expected, _lfwildcard, 4) != 0;
    }
    return result;
}

/* Removes a driver from the second processor. In: `modid`, the driver's number. Out: the driver loader's answer, or a
   loader error (an LF_ERR_ number, listed at the top of this file) when the loader could not be reached.
   The game calls it to unload a network or settings driver it no longer needs (unload_iop_module,
   module_unload_00232D00).
   Name: Sony's, from Monster Hunter's symbol list.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/eeloadfile.c sceSifUnloadModule
int sceSifUnloadModule(int modid) {
    /* Step 1. Connect to the driver loader if not yet connected, and check its version. */
    if (_lf_bind() < 0) {
        return LF_ERR_BIND;
    }
    if (_lf_version() != 0) {
        return LF_ERR_VERSION;
    }
    /* Step 2. Send the request and wait for the answer. */
    _lf_senddata.module.result = modid;
    /* 4 bytes go each way: the driver's number, then the answer. */
    if (sceSifCallRpc(&_lf_cd, LF_UNLOAD_MODULE, 0, &_lf_senddata, 4, &_lf_senddata, 4, 0, 0) < 0) {
        return LF_ERR_RPC;
    }
    return _lf_senddata.module.result;
}

/* Asks whether a driver with a given name is loaded on the second processor. The game uses it to avoid loading a
   driver twice. In: `name`. Out: the driver's number, or a negative number when it is not loaded or the loader could
   not be reached.
   Name: Sony's, from Capcom Fighting Evolution's symbol list.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/eeloadfile.c sceSifSearchModuleByName
int sceSifSearchModuleByName(const char *name) {
    /* Step 1. Connect to the driver loader if not yet connected, and check its version. */
    if (_lf_bind() < 0) {
        return LF_ERR_BIND;
    }
    if (_lf_version() != 0) {
        return LF_ERR_VERSION;
    }
    /* Step 2. Copy the name into the request, cut to the room there is. */
    strncpy(_lf_senddata.module.path, name, LF_PATH_MAX);
    _lf_senddata.module.path[LF_PATH_MAX - 1] = 0;
    /* Step 3. Send the request and wait for the answer. */
    if (sceSifCallRpc(&_lf_cd, LF_SEARCH_MODULE_BY_NAME, 0, &_lf_senddata, sizeof(LfModuleRequest), &_lf_senddata,
                      4, 0, 0) < 0) {
        return LF_ERR_RPC;
    }
    return _lf_senddata.module.result;
}

/* Asks which driver on the second processor owns a memory address (a place in its memory,
   counted in bytes). In: `addr`. Out: the driver's number, or a negative number.
   No code in the game calls it; it comes with the library.
   Name: Sony's, from Capcom Fighting Evolution's symbol list.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/eeloadfile.c sceSifSearchModuleByAddress
int sceSifSearchModuleByAddress(const void *addr) {
    /* Step 1. Connect to the driver loader if not yet connected, and check its version. */
    if (_lf_bind() < 0) {
        return LF_ERR_BIND;
    }
    if (_lf_version() != 0) {
        return LF_ERR_VERSION;
    }
    /* Step 2. Send the request and wait for the answer. */
    _lf_senddata.module.result = (int)addr;
    if (sceSifCallRpc(&_lf_cd, LF_SEARCH_MODULE_BY_ADDRESS, 0, &_lf_senddata, 4, &_lf_senddata, 4, 0, 0) < 0) {
        return LF_ERR_RPC;
    }
    return _lf_senddata.module.result;
}

/* Asks the second processor to read part of a program file from the disc into main memory. The game's own program
   parts are loaded another way; this is the console's general loader.
   In: `path`, the file; `section`, which part ("all" for everything); `data`, where to report the program's start
   address and data place ($gp); `cmd`, which loader request to use.
   Out: 0 when loaded, or a loader error (an LF_ERR_ number, listed at the top of this file).
   sceSifLoadElf and sceSifLoadElfPart call it.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/eeloadfile.c _sceSifLoadElfPart
int _sceSifLoadElfPart(const char *path, const char *section, LfElfData *data, int cmd) {
    /* Step 1. Connect to the loader if not yet connected, and check its version. */
    if (_lf_bind() < 0) {
        return LF_ERR_BIND;
    }
    if (_lf_version() != 0) {
        return LF_ERR_VERSION;
    }
    /* Step 2. Copy the file name and the part's name into the request, each cut to the room there is. */
    strncpy(_lf_senddata.module.path, path, LF_PATH_MAX);
    _lf_senddata.module.path[LF_PATH_MAX - 1] = 0;
    strncpy(_lf_senddata.module.args, section, LF_ARG_MAX);
    _lf_senddata.module.args[LF_ARG_MAX - 1] = 0;
    /* Step 3. Send the request and wait. */
    /* The answer is 16 bytes: four four-byte numbers. */
    if (sceSifCallRpc(&_lf_cd, cmd, 0, &_lf_senddata, sizeof(LfModuleRequest), &_lf_senddata, 16, 0, 0) < 0) {
        return LF_ERR_RPC;
    }
    /* Step 4. A start address of 0 says the load failed. Otherwise report the start address and data place ($gp). */
    if (_lf_senddata.module.result == 0) {
        return LF_ERR_LOAD;
    }
    data->epc = _lf_senddata.module.result;
    data->gp = _lf_senddata.module.modres;
    return 0;
}

/* Loads one named part of a program file into main memory. In: `path`, the file; `section`, the part; `data`, where to
   report its start address. Out: 0, or a loader error (an LF_ERR_ number, listed at the top of this file).
   No code in the game calls it; it comes with the library.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/eeloadfile.c sceSifLoadElfPart
int sceSifLoadElfPart(const char *path, const char *section, LfElfData *data) {
    return _sceSifLoadElfPart(path, section, data, LF_LOAD_ELF);
}

/* Loads a whole program file into main memory. In: `path`, the file; `data`, where to report its start address. Out:
   0, or a loader error (an LF_ERR_ number, listed at the top of this file).
   No code in the game calls it; it comes with the library.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/eeloadfile.c sceSifLoadElf
int sceSifLoadElf(const char *path, LfElfData *data) {
    return _sceSifLoadElfPart(path, D_00221418 /* "all" */, data, LF_LOAD_ELF);
}

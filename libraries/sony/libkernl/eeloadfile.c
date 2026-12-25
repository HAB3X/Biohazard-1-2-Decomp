// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > eeloadfile.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/eeloadfile.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names; where Outbreak's name
   differs, a #define line near the top swaps it in. The donor file's other parts are only declared here (named, without
   their code).
   The words these comments use are explained in libraries/README.md.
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
/* The loader errors (LF_ERR_ numbers): BIND, the loader on the second processor could not be reached; RPC, a
   request could not be sent; TYPE, a wrong kind of value; LOAD, the file did not load; VERSION, the loader is another
   version. */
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

/* Checks that the driver loader on the second processor is the version this library was built for. Out: 0 when they
   match or either side accepts any version; non-zero when they differ.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games; File 2 also has its own copy in eeloadfile_f2.c.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/eeloadfile.c _lf_version
int _lf_version(void)  {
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

/* Makes the driver loader forget its connection to the second processor. Needed after that processor has been
   restarted, so the next request connects afresh. Out: 0.
   Name: Sony's, from Capcom Fighting Evolution's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/eeloadfile.c sceSifLoadFileReset
int sceSifLoadFileReset(void)  {
    _bind_check = -1;
    memset(&_lfversion, 0, 4);
    return 0;
}

int _sceSifLoadModuleBuffer(void *addr, int arglen, const char *args, int *modres);

/* Removes a driver from the second processor. In: `modid`, the driver's number. Out: the driver loader's answer, or a
   loader error (an LF_ERR_ number, listed at the top of this file) when the loader could not be reached.
   The game calls it to unload a network or settings driver it no longer needs (unload_iop_module,
   module_unload_00232D00).
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games; File 2 also has its own copy in eeloadfile_f2.c.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/eeloadfile.c sceSifUnloadModule
int sceSifUnloadModule(int modid)  {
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
   Games: Both games; File 2 also has its own copy in eeloadfile_f2.c.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/eeloadfile.c sceSifSearchModuleByName
int sceSifSearchModuleByName(const char *name)  {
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
    if (sceSifCallRpc(&_lf_cd, LF_SEARCH_MODULE_BY_NAME, 0, &_lf_senddata, sizeof(LfModuleRequest), &_lf_senddata, 4, 0, 0) < 0) {
        return LF_ERR_RPC;
    }
    return _lf_senddata.module.result;
}

/* Asks which driver on the second processor owns a memory address (a place in its memory,
   counted in bytes). In: `addr`. Out: the driver's number, or a negative number.
   No code in the game calls it; it comes with the library.
   Name: Sony's, from Capcom Fighting Evolution's symbol list.
   Games: Both games; File 2 also has its own copy in eeloadfile_f2.c.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/eeloadfile.c sceSifSearchModuleByAddress
int sceSifSearchModuleByAddress(const void *addr)  {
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

/* Loads and starts a driver on the second processor from a copy already in that processor's memory. In: `addr`, where
   the copy is; `arglen`, `args`, text handed to the driver. Out: the driver's number, or a negative number on failure.
   No code in the game calls it; it comes with the library.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/eeloadfile.c sceSifLoadModuleBuffer
int sceSifLoadModuleBuffer(void *addr, int arglen, const char *args)  {
    int modres;
    return _sceSifLoadModuleBuffer(addr, arglen, args, &modres);
}

/* As sceSifLoadModuleBuffer, and also reports what the driver's start-up returned, in `modres`.
   The game starts the drivers built into its own program this way (start_embedded_iop_module, sys.c).
   Name: Sony's, from Capcom Fighting Evolution's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/eeloadfile.c sceSifLoadStartModuleBuffer
int sceSifLoadStartModuleBuffer(void *addr, int arglen, const char *args, int *modres)  {
    return _sceSifLoadModuleBuffer(addr, arglen, args, modres);
}

int _sceSifLoadModule(const char *path, int arglen, const char *args, int *modres, int cmd);

/* Loads and starts a driver on the second processor from a file. The game does this at start-up for every driver it
   needs: sound, controllers, memory cards, network.
   In: `path`, the file; `arglen`, `args`, text handed to the driver. Out: the driver's number, or a negative number on
   failure.
   Name: Sony's, from Capcom Fighting Evolution's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/eeloadfile.c sceSifLoadModule
int sceSifLoadModule(const char *path, int arglen, const char *args)  {
    int modres;
    return _sceSifLoadModule(path, arglen, args, &modres, LF_LOAD_MODULE);
}

/* As sceSifLoadModule, and also reports what the driver's start-up returned, in `modres`.
   Name: Sony's, from Capcom Fighting Evolution's symbol list.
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

/* Asks the second processor to read part of a program file from the disc into main memory. The game's own program
   parts are loaded another way; this is the console's general loader.
   In: `path`, the file; `section`, which part ("all" for everything); `data`, where to report the program's start
   address and data place ($gp); `cmd`, which loader request to use.
   Out: 0 when loaded, or a loader error (an LF_ERR_ number, listed at the top of this file).
   sceSifLoadElf and sceSifLoadElfPart call it.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games; File 2 also has its own copy in eeloadfile_f2.c.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/eeloadfile.c _sceSifLoadElfPart
int _sceSifLoadElfPart(const char *path, const char *section, LfElfData *data, int cmd)  {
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
   Games: Both games; File 2 also has its own copy in eeloadfile_f2.c.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/eeloadfile.c sceSifLoadElfPart
int sceSifLoadElfPart(const char *path, const char *section, LfElfData *data)  {
    return _sceSifLoadElfPart(path, section, data, LF_LOAD_ELF);
}

extern char D_0021A818[];

/* Loads a whole program file into main memory. In: `path`, the file; `data`, where to report its start address. Out:
   0, or a loader error (an LF_ERR_ number, listed at the top of this file).
   No code in the game calls it; it comes with the library.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games; File 2 also has its own copy in eeloadfile_f2.c.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/eeloadfile.c sceSifLoadElf
int sceSifLoadElf(const char *path, LfElfData *data)  {
    return _sceSifLoadElfPart(path, D_0021A818 /* "all" */, data, LF_LOAD_ELF);
}

/* Reads one number from the second processor's memory, which the main processor cannot reach by itself.
   In: `addr`, where; `value`, where to put it; `type`, its size: 0 one byte, 1 two bytes, 2 four bytes. Out: 0, or a
   loader error (an LF_ERR_ number, listed at the top of this file).
   No code in the game calls it; it comes with the library.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/eeloadfile.c sceSifGetIopAddr
int sceSifGetIopAddr(unsigned int addr, void *value, unsigned int type)  {
    /* Step 1. Connect to the loader service, and check the size is one of the three. */
    if (_lf_bind() < 0) {
        return LF_ERR_BIND;
    }
    if (type >= 3) {
        return LF_ERR_TYPE;
    }
    /* Step 2. Send the request and wait. */
    _lf_senddata.addr.addr.w = addr;
    _lf_senddata.addr.type = type;
    if (sceSifCallRpc(&_lf_cd, LF_GET_ADDR, 0, &_lf_senddata, sizeof(LfAddrRequest), &_lf_senddata, sizeof(LfAddrRequest), 0, 0) < 0) {
        return LF_ERR_RPC;
    }
    /* Step 3. Copy the answer out in the size asked for. */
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

/* Writes one number into the second processor's memory.
   In: `addr`, where; `value`, the number; `type`, its size: 0 one byte, 1 two bytes, 2 four bytes. Out: 0, or a
   loader error (an LF_ERR_ number, listed at the top of this file).
   No code in the game calls it; it comes with the library.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/eeloadfile.c sceSifSetIopAddr
int sceSifSetIopAddr(unsigned int addr, void *value, int type)  {
    /* Step 1. Connect to the loader service. */
    if (_lf_bind() < 0) {
        return LF_ERR_BIND;
    }
    /* Step 2. Put the address, size and number in the request. */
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
    /* Step 3. Send the request and wait. */
    /* The answer is 16 bytes: four four-byte numbers. */
    if (sceSifCallRpc(&_lf_cd, LF_SET_ADDR, 0, &_lf_senddata, sizeof(LfAddrRequest), &_lf_senddata, 16, 0, 0) < 0) {
        return LF_ERR_RPC;
    }
    return 0;
}

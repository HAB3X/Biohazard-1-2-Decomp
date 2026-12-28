/* BOTH GAMES | engine > starting up > sys.c */
/* The system setup at start-up: restarting the IOP (the PS2's second chip, which runs the disc, sound, network and USB
   drivers) with the game's modules (its driver programs), the engine's memory, the DMA channels (the hardware that
   copies memory without the main chip), the GS (the graphics chip) and the frame timer. fl and flPS2 are Capcom's
   prefixes for its low-level library.
   Games: Both games.
   Versions: Japanese. */
#include "sce.h"
#include "kernel.h"
#include "libgraph.h"
#include "ps2mem.h"
#include "cri.h"
#include "system.h"
#include "engine_decls.h"
#include "engine_files_and_disc_decls.h"
#include "sdk/libvu0.h"
#include "engine_starting_up_decls.h"
#include "capcom/gs_setup.h"
#include "engine_starting_up_types.h"
#ifdef VERSION_F1_PAL
#define WORK_MEMORY_SIZE 0x01700000
#else
#define WORK_MEMORY_SIZE 0x01600000
#endif

#ifdef VERSION_F2_PAL
#define WORK_MEMORY_ADDRESS 0x00880000   /* fixed: the others take the memory from malloc */
#endif

typedef struct {
    s32 index;
    s32 argLen;
    char *args;
} ModuleEntry;

typedef struct {
    s32 unk0;
    s32 count;
    DriveEntry entry[1];  /* offset from the file start; IOP address once copied */
} DriveDat;

ModuleEntry D_00216380[12] = {
    { 0, 0, 0 }, { 1, 0, 0 }, { 2, 0, 0 }, { 3, 0, 0 },
    { 4, 0, 0 }, { 5, 0, 0 }, { 6, 0, 0 }, { 7, 0, 0 },
    { 8, 0, 0 }, { 10, 0, 0 },
    { 9, 28, "thpri=39\0spucore=1\0debug=0\0" },
    { -1, 0, 0 },
};

void flPS2IopModuleLoad(char *path, s32 argLen, char *args, s32 tries);

void flPS2DmaInitControl(DmaQueue *q, s32 size, s32 (*handler)(s32));
extern s32 gPalCount;
extern s32 flSystemRenderOperation;
extern s32 flSystemRenderState;
extern s32 D_0023BA94;
extern s32 gTexCount;
extern void *D_0023BAD0;    /* free() for the engine */
extern void *D_0023BAD4;    /* malloc() for the engine */
#ifdef VERSION_F2   /* File 2's names */
#define D_0023BAD0 D_0024ACD8
#define D_0023BAD4 D_0024ACDC
#define D_0023BA94 D_0024AC9C
#endif
void mflInit(u32 base, u32 size, s32 align);
void flPS2SystemTmpBuffFlush(void);

#ifdef VERSION_F2_PAL   /* the entry before which the voices are set up */
#define VOICE_MODULE 10
#else
#define VOICE_MODULE 9
#endif

/* Loads and starts one program for the second processor (the IOP, which runs the disc, sound and controllers; its
   programs are "modules") from the boot archive DRIVE.DAT, already copied to IOP memory. It tries again until the load
   works and answers the number the module's own start-up gives back (no caller checks it). reset_iop_and_init_usb runs
   it for each module at start-up.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 start_embedded_iop_module(DriveDat *archive, s32 index, s32 argLen, char *args) {
    s32 result;
    void *module = (void *)archive->entry[index].offset;

    while (sceSifLoadStartModuleBuffer(module, argLen, args, &result) < 0) {
    }
    return result;
}

/* Restarts the second processor (the IOP, which runs the disc, sound and controllers), loads its programs ("modules")
   from the boot archive DRIVE.DAT and starts the hard disk, USB and USB keyboard drivers. Runs once at start-up
   (init_iop_and_graphics_hardware), while the screen is still black.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void reset_iop_and_init_usb(void) {
    s32 fd, size, id;
    DriveEntry *entry;
    sceSifDmaData dma;
    s32 i, n;
    DriveDat *drive = (DriveDat *)PS2_RAM(0x01000000);
    u8 *iop;
    ModuleEntry *m;

    /* Restart the IOP with the game's own system file and wait until it is back. */
    sceSifInitRpc(0);
    sceSifInitIopHeap();
    sceCdInit(0);
    sceFsReset();
    while (!sceSifRebootIop(D_00231A40)) {
    }
    while (!sceSifSyncIop()) {
    }
    sceSifInitRpc(0);
    sceSifLoadFileReset();
    sceFsReset();
    sceSifInitIopHeap();
    sceCdInit(0);
    sceCdMmode(2);

    /* Read DRIVE.DAT, copy it to IOP memory, and make each module's place point into that copy. */
    while ((fd = sceOpen(D_00231A70, 1)) < 0) {
    }
    size = sceLseek(fd, 0, 2);
    sceLseek(fd, 0, 0);
    sceRead(fd, drive, size);
    sceClose(fd);
    while ((iop = sceSifAllocIopHeap(size)) == NULL) {
    }
    dma.src = drive;
    dma.dest = iop;
    dma.size = size;
    dma.attr = 0;
    FlushCache(0);
    id = sceSifSetDma(&dma, 1);
    while (sceSifDmaStat(id) >= 0) {
    }
    n = drive->count;
    entry = D_01000008;
    for (i = 0; i < n; i++) {
        entry->offset += (s32)iop;
        entry++;
    }
    /* Start each module in the list's order; before the sound module (9) tell CRI's library how many sound streams
       to make ready (stereo ones and mono ones). */
    for (m = D_00216380; m->index != -1; m++) {
        if (m->index == VOICE_MODULE) {
#ifdef VERSION_F2
            ADXPS2_SetupVoice(1, 2);   /* 1 stereo stream, 2 mono */
#else
            ADXPS2_SetupVoice(2, 1);   /* 2 stereo streams, 1 mono */
#endif
        }
        start_embedded_iop_module(drive, m->index, m->argLen, m->args);
    }
    /* Free the copy, then start the hard disk drivers and the USB driver (USBD.IRX) and USB keyboard driver
       (USBKB.IRX, with "keybd=1"). */
    sceSifFreeIopHeap(iop);
#ifndef VERSION_F1_PAL   /* no hard disk and no USB keyboard in the PAL game */
    set_up_hdd_driver_stack();
#if !defined(VERSION_F2_US) && !defined(VERSION_F2_PAL)
    flPS2IopModuleLoad(D_00231A90, 0, NULL, 0);
#endif
    flPS2IopModuleLoad(D_00231AB0, 0x10, D_00231AD0, 0);
#endif
}

/* flPS2VramInit: flPS2 stands for Capcom's PS2 hardware code, Vram for graphics memory.
   Clears the records of what is in graphics memory (the memory pictures are drawn from): the 6 blocks it is split into
   and the 512 picture records. system_work_init runs it once at start-up, before any picture is loaded.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
void flPS2VramInit(void) {
    s32 i;

    gVramBlockCount = 0;
    gCurrentTexture = 1;
    for (i = 0; i < 6; i++) {
        flMemset(&gVramBlocks[i], 0, sizeof(VramBlock));
    }
    gVramNodeCount = 0;
    flVramList = NULL;
    for (i = 0; i < 512; i++) {
        flMemset(&flVramControl[i], 0, sizeof(TexEntry));
    }
}

/* Clears the engine's work area and takes its memory: 22 MB (0x01600000 bytes) from the program's memory store, 14 MB
   of it handed to a second memory keeper that gives out blocks; it points the engine's "take memory" and "give memory
   back" at them and sets the drawing's first settings (two fixed numbers, 0x202 and 0x0138B032, whose parts are not
   worked out yet). Answers 0 when there is not enough memory, else 1. Runs once at start-up.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
s32 system_work_init(void) {
    u32 mem;

    flMemset(&flPs2State, 0, sizeof(SysWork));
#ifdef VERSION_F2_PAL
    flPs2State.clearColor = 0xFF000000;
    flPS2VramInit();
    fmsInitialize(&flFMS, WORK_MEMORY_ADDRESS, WORK_MEMORY_SIZE, 0x40);
#else
    flPS2VramInit();
    mem = ((u32)malloc(WORK_MEMORY_SIZE + 0x3F) + 0x3F) & ~0x3F;
    if (mem == 0) {
        return 0;
    }
    fmsInitialize(&flFMS, mem, WORK_MEMORY_SIZE, 0x40);
#endif
    flPs2State.blockSize = 0xE00000;
    mem = flAllocMemoryS(flPs2State.blockSize);
    flPs2State.blockMem = mem;
    mflInit(mem, flPs2State.blockSize, 0x40);
    flPs2State.unk3F0 = 0;
    D_0023BAD4 = flAllocMemory;
    gTexCount = 0;
    gPalCount = 0;
    D_0023BAD0 = free;
    flClayNum = 0;
    D_0023BA94 = 100;
#if defined(VERSION_F2) || defined(VERSION_F1_US) || defined(VERSION_F1_PAL)
    D_0024AC1C = 0;
#endif
    flPs2State.unk3EC = -1;
    flSystemRenderState = 0x202;
    flSystemRenderOperation = 0x0138B032;
    return 1;
}

/* Takes the two 512 KB areas that hold each frame's drawing orders (one is filled while the other is drawn) and points
   at the first. Runs once at start-up (flInitialize), before the first picture.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
void flPS2SystemTmpBuffInit(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        flPs2State.bufHandle[i] = flPS2GetSystemMemoryHandle(0x80000, 1);
    }
    flPS2SystemTmpBuffFlush();
}

/* Points the drawing-order area (512 KB, see flPS2SystemTmpBuffInit) at this frame's half and rewinds it to its start.
   Runs every frame when the pictures swap (flFlip) and when the list of transfers to the graphics chip has been sent.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0016F900
void flPS2SystemTmpBuffFlush(void) {
    switch (flPs2State.bufState) {
    case 0:
    case 2:
    case 1:
        flPs2State.bufBase = flPS2GetSystemBuffAdrs(flPs2State.bufHandle[flPs2State.bufIndex]);
        flPs2State.bufCur = flPs2State.bufBase;
        flPs2State.bufEnd = flPs2State.bufBase + 0x80000;
        break;
    }
}

/* Restarts the second processor (the IOP) with its programs, sets up the engine's memory, resets the graphics chip's
   input paths and the transfer unit (DMA: it copies data to the graphics chip without the processor), notes the ten
   transfer channels, resets vector unit 0 (VU0, a maths helper chip) and starts the transfer queue to vector unit 1
   (VU1, which turns models into screen shapes; 4,096 entries). Answers 0 on a failure, else 1. Runs once at start-up
   (flInitialize).
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese. */
// src: PAL-SERVER 0x00195E00 GUESS (confidence: medium)
s32 init_iop_and_graphics_hardware(void) {
    s32 i;

    reset_iop_and_init_usb();
    if (system_work_init() == 0) {
        return 0;
    }
    sceGsResetPath();
    sceDmaReset(1);
    for (i = 0; i < 10; i++) {
        flPs2State.dmaChan[i] = sceDmaGetChan(i);
    }
    sceVpu0Reset();
    flPs2VIF1Control.channel = 1;
    flPS2DmaInitControl(&flPs2VIF1Control, 0x1000, flPS2DmaInterrupt);
    return 1;
}

/* flInitialize: fl stands for Capcom's low-level library.
   Starts the whole system: the second processor and hardware, the drawing-order areas, the graphics memory, the
   display, the controllers, and the frame timer (one of the console's counters, set to count the processor's clock
   ticks). The caller passes the screen's width and height (640 by 448 dots), but this code never uses them. Answers 0
   on a failure, else 1. Runs once at start-up, while the screen is black; the start-up loop calls it again until it
   works.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
s32 flInitialize(s32 width, s32 height) {
    if (init_iop_and_graphics_hardware() == 0) {
        return 0;
    }
    flPS2SystemTmpBuffInit();
    flPs2State.swapWait = 0;
    flPs2State.nextSwapWait = 0;
    flPs2State.vcount = 0;
    flPS2VramFullClear();
#ifdef VERSION_F2_PAL
    D_0024AC1C = 2;
#endif
#if defined(VERSION_F1_PAL) || defined(VERSION_F2_PAL)
    Gs_SetupDisplay(4, 4, 1, 1, 1);
#else
    Gs_SetupDisplay(4, 4, 1, 0, 1);
#endif
    Gs_ShowFrame(0, 1);
    flPADInitialize();
    while ((flPs2State.vsync = sceGsSyncV(0)) != 0) {
    }
    HW_REG32(0x10000810) = 0x80;   /* T1_MODE: count bus clocks */
    HW_REG32(0x10000800) = 0;      /* T1_COUNT */
    return 1;
}

/* flInitPhaseStarted: fl stands for Capcom's low-level library.
   Marks the drawing system as being set up (bufState 0: not ready to draw; 1 is a frame being drawn, 2 a frame
   finished). Gs_InitRenderState runs it before it sets up the drawing state, once at start-up (flInitialize sets up the
   display).
   Name: from Street Fighter III 3rd Strike's decomp, which has the same library.
   Games: Both games.
   Versions: Japanese. */
void flInitPhaseStarted(void) {
    flPs2State.bufState = 0;
}

/* flInitPhaseFinished: fl stands for Capcom's low-level library.
   Marks the drawing system's set-up as done (bufState 2, the same mark as a finished frame). Gs_InitRenderState runs it
   when the drawing state is set up, once at start-up (flInitialize sets up the display).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: File 1 only.
   Versions: Japanese. */
// src: MH1 0x0018D890
void flInitPhaseFinished(void) {
    flPs2State.bufState = 2;
}

/* Sets the frame rate from the next frame on. The TV redraws its screen 60 times a second; the picture changes only
   after more redraws than wait, so 0 is 60 frames a second, 1 is 30 and 2 is 20. Start-up (gameinit.c) sets 1, so the
   game runs at 30 a second.
   Name: from Monster Hunter 1's symbols.
   Games: File 1 only.
   Versions: Japanese. */
// src: MH1-SYM 0x0018D8A0
void flSetFPS(s32 wait) {
    flPs2State.nextSwapWait = wait;
}

/* Stores where the model entries live (gClays: 640 "clays", Capcom's word for one model being drawn, 384 bytes each, in
   a 240 KB, 0x3C000-byte, area taken at start-up). Runs once at start-up (gameinit.c); the model drawing
   (mesh_packets.c) then finds a free entry there for each model.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void set_clay_buffer_address(s32 value) {
    gClays = value;
}

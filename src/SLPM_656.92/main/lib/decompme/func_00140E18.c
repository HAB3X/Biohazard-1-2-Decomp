// cc: ee-gcc2.96 -O2 -G0 -g2
/* From a matched decomp.me scratch (decomp.me/scratch/iOA45): iOA45.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define sjx_sndcbf func_00140E18
#define SJCK_LEN_MAX (0x7fffffff)
#define SJ_GetChunk(sj,id,nbyte,ck) (*(sj)->vtbl->GetChunk)(sj, id, nbyte, ck)

typedef unsigned char Uint8;

typedef char Sint8;

typedef unsigned short Uint16;

typedef signed short Sint16;

typedef unsigned int Uint32;

typedef signed int Sint32;

typedef struct _UUID {
    Uint32 Data1;
    Uint16 Data2;
    Uint16 Data3;
    Uint8 Data4[8];
} UUID;

typedef struct {
 Sint8 *data;
 Sint32 len;
} SJCK;

typedef struct {
 struct _sj_vtbl *vtbl;
} SJ_OBJ;

typedef SJ_OBJ *SJ;

typedef struct _sj_vtbl {
 void (*QueryInterface)();
 void (*AddRef)();
 void (*Release)();
 void (*Destroy)(SJ sj);
 UUID *(*GetUuid)(SJ sj);
 void (*Reset)(SJ sj);
 void (*GetChunk)(SJ sj, Sint32 id, Sint32 nbyte, SJCK *ck);
 void (*UngetChunk)(SJ sj, Sint32 id, SJCK *ck);
 void (*PutChunk)(SJ sj, Sint32 id, SJCK *ck);
 Sint32 (*GetNumData)(SJ sj, Sint32 id);
 Sint32 (*IsGetChunk)(SJ sj, Sint32 id, Sint32 nbyte, Sint32 *rbyte);
 void (*EntryErrFunc)(SJ sj,
     void (*func)(void *obj, Sint32 ecode), void *obj);
} SJ_IF;

void SJCRS_Lock(void);

void SJCRS_Unlock(void);

typedef struct {
    unsigned int data;
    unsigned int addr;
    unsigned int size;
    unsigned int mode;
} sceSifDmaData;

typedef void (*RcvCbf)(void *, void *, Sint32);

typedef void (*SndCbf)(void *, void *, Sint32);

typedef struct {
    Sint8 unk0;
    Sint8 unk1;
    Sint8 unk2;
    Sint8 unk3;
    Sint32 unk4;
    Sint32 unk8;
    void *unkC;
    Sint32 unk10;
    Sint32 *unk14;
    void *unk18;
    Sint32 unk1C;
    RcvCbf rcvcbf;
    Sint32 unk24;
    SndCbf sndcbf;
    Sint32 unk2C;
    sceSifDmaData dma_data;
    Sint32 unk40;
} DTX_OBJ;

typedef DTX_OBJ *DTX;

void DTX_SetRcvCbf(DTX dtx, void (*func)(), void *object);

void DTX_SetSndCbf(DTX dtx, void (*func)(), void *object);

extern ;

extern ;

extern ;

extern ;

extern ;

extern ;

extern ;

extern ;

extern ;

extern ;

extern ;

extern ;

extern ;

extern ;

typedef struct {
    Sint32 unk0;
    SJ sj;
} SJX_UNK_0;

typedef struct {
    Sint8 unk0;
    Sint8 id;
    Sint16 unk2;
    SJX_UNK_0 *unk4;
    SJCK chunk;
} SJX_UNK_1;

typedef struct {
    Sint32 count;
    Sint32 reserved4;
    Sint32 reserved8;
    Sint32 reservedC;
    SJX_UNK_1 items[0];
} SJX_UNK_2;

typedef struct {
    Sint8 unk0;
    Sint8 unk1;
    Sint16 unk2;
    SJ sj;
    Sint32 unk8;
    Sint32 unkC;
    SJX_UNK_0 * unk10;
} SJX_OBJ;

typedef SJX_OBJ* SJX;

#define SJX_MAX_OBJ 32

extern SJX_OBJ sjx_obj[SJX_MAX_OBJ];

// src: DECOMPME iOA45.c sjx_sndcbf
void sjx_sndcbf(void* object, void* arg1, Sint32 arg2)  {
    SJCK chunk;
    SJX sjx;
    Sint32 j;
    Sint32 i;
    SJX_UNK_2* head = arg1;
    SJX_UNK_1* items = head->items;
    SJX_UNK_1* item;

    j = 0;

    SJCRS_Lock();

    for (i = 0; i < SJX_MAX_OBJ; i++) {
        sjx = &sjx_obj[i];
        
        if (sjx->unk0 != 1) {
            continue;
        }
        
        while (1) {
            if (j == 0x80) {
                goto end;
            }

            SJ_GetChunk(sjx->sj, sjx->unkC, SJCK_LEN_MAX, &chunk);

            if (chunk.len == 0) {
                break;
            }

            items[j].unk0 = 0;
            items[j].unk4 = sjx->unk10;
            items[j].id = sjx->unkC;
            items[j].chunk = chunk;
            items[j].unk2 = sjx->unk2;
            j++;
        }
    }

end:
    SJCRS_Unlock();
    head->count = j;
}

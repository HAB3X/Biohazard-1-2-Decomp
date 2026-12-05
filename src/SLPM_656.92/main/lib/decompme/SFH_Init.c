// cc: ee-gcc2.96 -O2 -g2 -G0
/* From a matched decomp.me scratch (decomp.me/scratch/tFn8R): tFn8R.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define sfh_init_cont sfh_init_cnt
#define sfh_objinf sfh_pool
#define sfhlib_version_dummy sfh_verstr_ptr

typedef unsigned char Uint8;

typedef int Sint32;

#ifndef MWPLY_DEFINED
#define MWPLY_DEFINED
#endif

typedef struct {
    Sint32 status;
    void* header_data;
    Sint32 data_size;
    Sint32 sfm_version;
} SfhObj;

typedef struct {
    Sint32 max_handles;
    Sint32 num_handles_in_use;
    SfhObj* work;
} SfhObjInfo;

char* SFH_GetSbverStr();

void initLibWork(Sint32 num_handles, SfhObj* work);

void initObjInf(SfhObjInfo*, Sint32 num_handles, SfhObj* work);

extern Sint32 sfh_init_cont;

extern SfhObjInfo sfh_objinf;

extern Uint8* sfhlib_version_dummy;

// src: DECOMPME tFn8R.c SFH_Init
void SFH_Init(Sint32 num_handles, void* work)  {
    if (sfh_init_cont <= 0) {
        sfh_init_cont++;
        sfhlib_version_dummy = SFH_GetSbverStr();
        initLibWork(num_handles, work);
        initObjInf(&sfh_objinf, num_handles, work);
    }
}

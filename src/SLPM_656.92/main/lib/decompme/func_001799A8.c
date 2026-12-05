// cc: ee-gcc2.96 -O2
/* From a matched decomp.me scratch (decomp.me/scratch/qDzlI): qDzlI.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define SFH_AnlyElemTimStmp func_001799A8
#define TRUE	(1)

typedef unsigned char Uint8;

typedef short int Sint16;

typedef int Sint32;

typedef Sint32 Bool;

#ifndef MWPLY_DEFINED
#define MWPLY_DEFINED
#endif

typedef struct {
    char buffer[0xC];
} SfhFname;

typedef struct {
    char buffer[0xC];
} SfhTimestamp;

typedef struct {
    char buffer[0x20];
} SfhToolInfo;

typedef struct {
    char buffer[0x40];
} SfhComment;

typedef struct {
    /* 0x0  */ SfhFname filename;
    /* 0xC  */ SfhTimestamp timestamp;
    /* 0x18 */ Uint8 streamId;
    /* 0x19 */ char reserved[0x27]; // Data here depends on stream ID
} SFD_STREAM_HEADER;

typedef struct {
    /* 0x0 */ Sint32 header_size;
    /* 0x4 */ Uint8 pack_type;
    char _pad_0x5[0x3];
    /* 0x8 */ Sint16 pack_size_len;
    char _pad_0xA[0x2];
    /* 0xC */ Sint32 pack_size;
} SFD_PACKET_HEADER;

typedef struct {
    /* 0x0 */ Uint8 num_elem_total;
    /* 0x1 */ Uint8 num_elem_audio;
    /* 0x2 */ Uint8 num_elem_video;
    /* 0x3 */ Uint8 num_elem_prv;
    /* 0x4 */ Sint32 byte_rate;
    /* 0x8 */ Sint32 max_ply_len_audio;
    /* 0xC */ Sint32 max_ply_len_video;
    /* 0x10 */ Sint32 max_frame_num;
} SFD_ELEM_HEADER;

typedef struct {
    /* 0x0  */ char field_0x0[0x20];
    /* 0x20 */ char signature[0x20];
    /* 0x40 */ SfhFname filename;
    /* 0x4C */ SfhTimestamp timestamp;
    /* 0x48 */ char reserved_0x48[0x8];
    /* 0x60 */ SfhToolInfo tool_inf;
    /* 0x80 */ SFD_PACKET_HEADER hdr_pket;
    /* 0x90 */ char field_0x90[0x20];
    /* 0xB0 */ SFD_ELEM_HEADER hdr_elem;
    /* 0xC4 */ char field_0xc4[0x1C];
    /* 0xE0 */ SfhComment comment;
    /* 0x120 */ char field_0x120[0x60];
    /* 0x180 */ SFD_STREAM_HEADER streamHeaders[0x1A];
} SFD_HEADER;

typedef struct {
    Sint32 status;
    SFD_HEADER* header_data;
    Sint32 data_size;
    Sint32 sfm_version;
} SfhObj;

typedef SfhObj *Sfh;

// src: DECOMPME qDzlI.c SFH_AnlyElemTimStmp
Bool SFH_AnlyElemTimStmp(Sfh sfh, Uint8 stream_id, SfhTimestamp* timstmp)  {
    SFD_STREAM_HEADER* stream_hdr = getElemInfPtr(sfh, stream_id);
    if (stream_hdr) {
        memset(timstmp, 0, sizeof(SfhTimestamp) + 1);
        *timstmp = stream_hdr->timestamp;
        return TRUE;
    }
    return stream_hdr;
}

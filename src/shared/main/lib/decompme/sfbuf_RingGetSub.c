// cc: ee-gcc2.96 -O2 -g3
/* From a decomp.me scratch (decomp.me/scratch/X13jD), changed to Outbreak's version: X13jD.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define NULL ((void *)0)

typedef signed int     s32;

typedef unsigned int   u32;

#define OK		(0)

typedef unsigned char Uint8;

typedef signed char Sint8;

typedef short unsigned int Uint16;

typedef short int Sint16;

typedef unsigned int Uint32;

typedef int Sint32;

typedef float Float32;

typedef Sint32 Bool;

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
	void (*EntryErrFunc)(SJ sj, void (*func)(void *obj, Sint32 ecode), void *obj);
} SJ_IF;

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
    Sint32 num_elem_total;
    Sint32 num_audio_channels;
    Sint32 num_video_channels;
    Sint32 num_elem_prv;
    Sint32 max_ply_len_aud;
    Sint32 max_ply_len_vid;
    Sint32 max_num_frames;
    Sint32 stream_0xBD;
    Sint32 stream_0xBF;
    Sint32 audio_stream_id;
    Sint32 video_stream_id;
} SFHDS_SYS_INFO;

typedef struct {
    Sint32 codec;
    Sint32 layer;
    Sint32 channel_num;
    Sint32 sample_hz;
} SFHDS_AUDIO_INFO;

typedef struct {
    Sint32 codec;
    Sint32 bit_rate;
    Sint32 pic_width;
    Sint32 pic_height;
    Sint32 pic_rate;
} SFHDS_VIDEO_INFO;

typedef struct {
    Sint32 status;
    Sint32 major_version;
    Sint32 minor_version;
    Sint32 byte_rate;
    Sint32 header_size;
    Sint32 pack_type;
    Sint32 packet_size_len;
    Sint32 packet_size;
    SFHDS_SYS_INFO sys;
    SFHDS_AUDIO_INFO audio;
    SFHDS_VIDEO_INFO video;
    Sint32 has_ftr_info; // <- Struct start?
    Sint32 ftr_col_type;
    Sint32 ftr_pic_type;
    Sint32 ftr_fix_flag;
    Sint32 ftr_shc_fix_flag;
    Sint32 ftr_expand;
    Sint32 ftr_gop_n;
    Sint32 ftr_gop_m; // <- Struct end?
    Sint32 header_data_size;
    SFD_HEADER header_data;
} SFHDS_Fhd;

typedef void* SFPLY;

typedef unsigned int undefined4;

typedef struct {
	Sint32 (*Init)();
	Sint32 (*Finish)();
	Sint32 (*ExecServer)();
	Sint32 (*Create)(SFPLY sfd);
	Sint32 (*Destroy)(SFPLY sfd);
	Sint32 (*Standby)();
	Sint32 (*Start)();
	Sint32 (*Stop)();
	Sint32 (*Pause)();
	Sint32 (*GetWrite)(SFPLY sfd);
	Sint32 (*AddWrite)(SFPLY sfd);
	Sint32 (*GetRead)(SFPLY sfd, void*);
	Sint32 (*AddRead)(SFPLY sfd, void*);
	Sint32 (*Seek)(SFPLY sfd);
} SfdTrVtable;

typedef struct {
    /* 0x0  */ SfdTrVtable* in_mem;
    /* 0x4  */ SfdTrVtable* mps;
    /* 0x8  */ SfdTrVtable* mpv;
    /* 0xC  */ SfdTrVtable* adxt;
    /* 0x10 */ SfdTrVtable* field_0x10;
    /* 0x14 */ SfdTrVtable* field_0x14;
    /* 0x18 */ SfdTrVtable* vo_manu;
    /* 0x1C */ SfdTrVtable* ao_auto;
    /* 0x20 */ SfdTrVtable* uo;
} SfdTrSetup;

typedef struct {
	/* 0x0   */ undefined4 prep_flg;
	/* 0x4   */ undefined4 term_flg;
	/* 0x8   */ undefined4 handle;
	char _pad[0x88C];
	/* 0x898 */ SfdTrVtable* tr_vtbl;
	/* 0x89C */ undefined4 buf_handle_idx_2;
	/* 0x8A0 */ undefined4 buf_handle_idx[3];
    /* 0x8AC */ Sint32 field_0x8AC;
	char _pad2[0x20];
} SF_TRN_OBJ;

typedef struct {
	/* 0x0  */ SfdTrSetup* tr_setup;
	/* 0x4  */ void* input_buf_data; // System, Video and Audio
	/* 0x8  */ undefined4 sys_in_buf;
	/* 0xC  */ undefined4 vid_in_buf;
	/* 0x10 */ undefined4 aud_in_buf;
	/* 0x14 */ undefined4 field_0x14;
    /* 0x18 */ undefined4 field_0x18;
    /* 0x1C */ undefined4 field_0x1C;
    /* 0x20 */ undefined4 field_0x20;
    /* 0x24 */ undefined4 field_0x24;
	/* 0x28 */ undefined4 pack_size;
	/* 0x2C */ Sint32 num_frame_pools;
	/* 0x30 */ Sint32 max_width;
	/* 0x34 */ Sint32 max_height;
	/* 0x38 */ Sint32 buffer_format;
    /* 0x3C */ undefined4 field_0x3C;
} SfdCrePrm;

typedef struct {
    /* 0x0  */ undefined4 field_0x0;
    /* 0x4  */ undefined4 field_0x4;
    /* 0x8  */ undefined4 field_0x8;
    /* 0xC  */ undefined4 field_0xC;
    /* 0x10 */ undefined4 field_0x10;
    /* 0x14 */ undefined4 field_0x14;
    /* 0x18 */ undefined4 field_0x18;
} SfdTimeCode;

typedef struct {
    /* 0x0  */ undefined4 field_0x0;
    /* 0x4  */ SfdTimeCode time_code;
    /* 0x20 */ undefined4 field_0x20;
    /* 0x24 */ undefined4 field_0x24;
} SfdTtu;

typedef Sint32 (*SfdTimeFunction)(SFPLY sfd, u32, u32, u32);

typedef struct {
    /* 0x0   */ SfdTimeFunction time_functions[6];
    /* 0x18  */ undefined4 is_skip_fn;
    /* 0x1C  */ SfdTtu ttu1;
    /* 0x44  */ SfdTtu ttu2;
    /* 0x6C  */ SfdTtu ttu3;
    /* 0x94  */ SfdTtu ttu4;
    /* 0xBC  */ SfdTtu ttu5;
    /* 0xE4  */ SfdTtu ttu6;
    /* 0x10C */ undefined4 start_sample;
    /* 0x110 */ undefined4 sample_frequency;
    /* 0x114 */ Sint32 field_0x114;
    /* 0x118 */ Sint32 audio_sample_presentation_timestamp;
    /* 0x11C */ undefined4 field_0x11C;
    /* 0x120 */ undefined4 field_0x120;
    /* 0x124 */ undefined4 field_0x124;
    /* 0x128 */ undefined4 field_0x128[32];
    /* 0x1A8 */ undefined4 field_0x1A8;
    /* 0x1AC */ undefined4 field_0x1AC;
    /* 0x1B0 */ undefined4 field_0x1B0;
    /* 0x1B4 */ undefined4 field_0x1B4;
    /* 0x1B8 */ undefined4 field_0x1B8[32];
    /* 0x238 */ undefined4 field_0x238;
    /* 0x23C */ undefined4 field_0x23C;
    /* 0x240 */ undefined4 field_0x240;
    /* 0x244 */ undefined4 field_0x244;
    /* 0x248 */ undefined4 field_0x248;
    /* 0x24C */ undefined4 field_0x24C;
    /* 0x250 */ undefined4 field_0x250;
    /* 0x254 */ undefined4 field_0x254;
    /* 0x258 */ undefined4 field_0x258;
    /* 0x25C */ undefined4 field_0x25C;
    /* 0x260 */ undefined4 field_0x260;
    /* 0x264 */ Sint32 field_0x264;
    /* 0x268 */ undefined4 speed;
    /* 0x26C */ undefined4 field_0x26C;
    /* 0x270 */ undefined4 field_0x270;
    /* 0x274 */ undefined4 field_0x274;
    /* 0x278 */ undefined4 field_0x278;
    /* 0x27C */ Float32 field_0x27C;
    /* 0x280 */ undefined4 field_0x280;
    /* 0x284 */ Float32 field_0x284;
    /* 0x288 */ undefined4 field_0x288;
    /* 0x28C */ undefined4 field_0x28C;
    /* 0x290 */ undefined4 ext_clock_fn;
    /* 0x294 */ undefined4 field_0x294;
    /* 0x298 */ undefined4 field_0x298;
    /* 0x29C */ undefined4 sample_rate_hz;
} SF_TIM_OBJ;

typedef struct {
    /* 0x0  */ undefined4 field_0x0;
    /* 0x4  */ undefined4 field_0x4;
} SfdBufDlm;

typedef struct {
    /* 0x0  */ char _pad1[0x4];
    /* 0x4  */ SJ ring_sj;
    /* 0x8  */ undefined4 field_0x18;
    /* 0xC  */ Sint32 ring_buf_size;
    /* 0x10 */ char _pad2[0x8];
    /* 0x18  */ SfdBufDlm dlm;
    /* 0x20 */ Sint32 wtot;
    /* 0x24 */ Sint32 rtot;    
} SfdBufRing;

typedef struct {
    /* 0x0   */ char _pad0[0x4];
    /* 0x4   */ Sint32 used;
    /* 0x8   */ Sint32 prep_flg;
    /* 0xC   */ Sint32 term_flg;
    /* 0x10  */ SfdBufRing ring;
    /* 0x38  */ char _pad3[0x3C];     /* Outbreak's buffer is 116 bytes */
} SF_BUF_OBJ;

typedef SF_BUF_OBJ *SFBUF;

typedef struct {
	/* 0x0    */ SfdCrePrm cprm;
	/* 0x40   */ char _pad0[0x30];
	/* 0x70   */ SFHDS_Fhd file_header;
	/* 0x904  */ char _pad1[0x94];
	/* 0x998  */ undefined4 conds[100];
	/* 0xB28  */ undefined4 usr_conds[100];
	/* 0xCB8  */ SF_TIM_OBJ sftim;
	/* 0xF58  */ char _pad2[0x1E8];
	/* 0x1140 */ SF_BUF_OBJ buffer_handles[8];     /* Outbreak's place */
	/* 0x3378 */ SF_TRN_OBJ tr_in_mem;
	/* 0x3C48 */ SF_TRN_OBJ tr_mps;
	/* 0x4518 */ SF_TRN_OBJ tr_mpv;
	/* 0x4DE8 */ SF_TRN_OBJ tr_adxt;
	/* 0x56B8 */ SF_TRN_OBJ tr_4;
	/* 0x5F88 */ SF_TRN_OBJ tr_5;
	/* 0x6858 */ SF_TRN_OBJ tr_vo_manu; // Video Out Manual
	/* 0x7128 */ SF_TRN_OBJ tr_ao_auto; // Audio Out Auto
	/* 0x79F8 */ SF_TRN_OBJ tr_u0;
	// ...
} SF_PLY_OBJ;

typedef struct {
    unsigned int pad;
} SfdCs;

Sint32 sfbuf_PeekChunk(SJ ring_sj, Sint32 id, SJCK* chunk1, SJCK* chunk2);

typedef struct {
    /* 0x0  */ SJCK chunk1;
    /* 0x8  */ SJCK chunk2;
    /* 0x10 */ Sint32 field_0x10;
    /* 0x14 */ Sint32 field_0x14;
    /* 0x18 */ Sint32 field_0x18;
} SfdBufRingSub;

void SFLIB_LockCs(SfdCs *cs);

void SFLIB_UnlockCs(SfdCs *cs);

// src: DECOMPME X13jD.c sfbuf_RingGetSub
Bool sfbuf_RingGetSub(SF_PLY_OBJ* sfd, s32 buf_index, SfdBufRingSub* ring_sub, Sint32 id)  {
    SfdCs cs;
    SJCK chunk1;
    SJCK chunk2;
    s32 used;
    SJ ring_sj;
    SFBUF sfbuf;
    SFBUF buffers; 
    
    buffers = (SFBUF)&sfd->buffer_handles;
    sfbuf = &buffers[buf_index];
    ring_sj = sfbuf->ring.ring_sj;

    ring_sub->chunk1.data = NULL;
    ring_sub->chunk1.len = 0;
    ring_sub->chunk2.data = NULL;
    ring_sub->chunk2.len = 0;   
    ring_sub->field_0x14 = 0;
    ring_sub->field_0x18 = 0;
    used = sfbuf->used;
    ring_sub->field_0x10 = 0;

    if (used && ring_sj) {
        SFLIB_LockCs(&cs);
        sfbuf_PeekChunk(ring_sj, id, &chunk1, &chunk2);
        ring_sub->chunk1.data = chunk1.data;
        ring_sub->chunk1.len = chunk1.len;
        ring_sub->chunk2.data = chunk2.data;
        ring_sub->chunk2.len = chunk2.len;
        SFLIB_UnlockCs(&cs);
        return OK;
    }
    return OK;
}

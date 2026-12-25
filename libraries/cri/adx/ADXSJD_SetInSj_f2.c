// cc: ee-gcc2.96 -O2 -G0 -g2
/* FILE 2 ONLY | libraries > cri > adx > ADXSJD_SetInSj_f2.c */
/* From a matched decomp.me scratch (decomp.me/scratch/Pt3cn): Pt3cn.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data.
   Words used here: a pipe is CRI's queue of data (SJ) between two parts of the library, with two lanes: free room
   (SJ_LIN_FREE) and waiting data (SJ_LIN_DATA); the decoder (unpacker) turns packed sound data back into sound values;
   AHX and AC-3 are two other ways of packing sound (AHX mostly for speech, AC-3 for surround sound).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

#define ADXB_SetAhxInSj notify_optional_AHX_plugin_of_outer_input_stream_replacement

typedef signed char Sint8;

typedef struct ADXB_OBJ *ADXB;
typedef struct SJ_OBJ *SJ;

/* the stream joint decoder, up to the members used here */
typedef struct {
    /* 0x00 */ Sint8 used;
    /* 0x01 */ Sint8 state;
    /* 0x02 */ Sint8 maxnch;
    /* 0x03 */ Sint8 unk3;
    /* 0x04 */ ADXB adxb;
    /* 0x08 */ SJ unk8; /* the input stream joint */
} ADXSJD_OBJ;

typedef ADXSJD_OBJ *ADXSJD;

void ADXB_SetAhxInSj(ADXB adxb, SJ sj);
void ADXB_SetAc3InSj(ADXB adxb, SJ sj);

/* Sets the pipe a sound decoder takes its packed data from (a pipe is CRI's holder for data on its way from one part
   to another), and tells the AHX and AC-3 parts about it too. unk8, the decoder's own note of its pipe, keeps it.
   adxt_start_sj runs it when a sound player starts.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: File 2 only.
   Versions: Japanese. */
// src: DECOMPME Pt3cn.c ADXSJD_SetInSj
void ADXSJD_SetInSj(ADXSJD sjd, SJ sj)  {
    sjd->unk8 = sj;
    ADXB_SetAhxInSj(sjd->adxb, sj);
    ADXB_SetAc3InSj(sjd->adxb, sj);
}

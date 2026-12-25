// cc: ee-gcc2.96 -O2
/* FILE 1 ONLY | libraries > cri > sofdec > sfxalp_InitLibWork_f1.c */
/* CRI Sofdec effects: the work of the alpha part.
   From a matched decomp.me scratch (decomp.me/scratch/xA8Ur).
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
#define sfxa_work sfxa_lib
#define MAX_SFXA_HANDLES 0x8

typedef int Sint32;
typedef Sint32 Bool;

typedef enum {
	MWSFD_LUMIKEY_BLACK		= 0,
	MWSFD_LUMIKEY_WHITE		= 1,
	MWSFD_LUMIKEY_END
} MwsfdLumiKey;

typedef struct {
    MwsfdLumiKey lumi_key;
    Sint32 threshold_in;
    Sint32 threshold_out;
} AlphaKey;

typedef struct {
    Sint32 used;
    Bool need_updated_lumi_tbl;
    AlphaKey key;
} SFXA_OBJ;

typedef struct {
    Sint32 num_handles_allocated;
    Sint32 num_handles;
    SFXA_OBJ handles[MAX_SFXA_HANDLES];
} SFXA_LIBWORK;

extern SFXA_LIBWORK sfxa_work;

/* Clears the see-through part's shared record, with room for 8 see-through records.
   Name: CRI's, from Monster Hunter's symbol list. Runs once, when the see-through part starts (SFXA_Init).
   Games: File 1 only.
   Versions: Japanese. */
// src: DECOMPME xA8Ur.c sfxalp_InitLibWork
void sfxalp_InitLibWork(void) {
    memset(&sfxa_work, 0, sizeof(SFXA_LIBWORK));
    sfxa_work.num_handles = MAX_SFXA_HANDLES;
}

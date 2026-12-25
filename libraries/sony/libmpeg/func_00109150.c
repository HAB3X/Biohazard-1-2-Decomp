// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* BOTH GAMES | libraries > sony > libmpeg > func_00109150.c */
/* From Syphon Filter: The Omega Strain's decomp (zm2283145/syphon-filter-omega-strain-decomp, used with the author's permission): src/lib/libmpeg/func_00109150.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "sdk/libmpeg.h"
extern long __muldi3(long, long);

// src: SYPHON src/lib/libmpeg/func_00109150.c _getPtsDtsFlags
void _getPtsDtsFlags(_sceMpegDecoder *m, _sceMpegPicture *pic, long *pts, long *dts, long *flags)
    __asm__("_pictureTimeStamp");

/* Works out a decoded picture's time stamps, used to keep a movie's picture and sound together: its show time ("PTS",
   presentation time stamp) and its decode time ("DTS", decode time stamp, passed on as the picture has it). The
   movie player runs it for each picture it hands out. In: `m`, the decoder; `pic`, the picture; `pts`, `dts`,
   `flags`, where to put the two stamps and the picture's details.
   Name: Sony's, from Syphon Filter's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libmpeg/func_00109150.c _getPtsDtsFlags
void _getPtsDtsFlags(_sceMpegDecoder *m, _sceMpegPicture *pic, long *pts, long *dts, long *flags) {
    int base, n, f, odd;

    /* Step 1. The show time. When the decoder is counting pictures since the last stamp (has_pts_gap) and this
       picture has no stamp of its own (-1), work one out: the last stamp, plus the time one field lasts (pts_gap)
       times the fields shown since, halved. `odd` adds the half that halving drops: when the field count, the
       half-field switch and the field time are all odd, the half is rounded up, and the next picture's switch flips
       (half_field + 1). Otherwise use the picture's own stamp. */
    if (m->has_pts_gap) {
        if (pic->pts < 0 && (base = m->last_pts) >= 0) {
            n = m->field_count;
            f = m->half_field;
            odd = (n & 1) & ((f & 1) & (m->pts_gap & 1));
            *pts = base + ((int)(__muldi3(m->pts_gap, n) >> 1) + odd);
            if ((n & 1) & m->pts_gap)
                m->half_field = f + 1;
        } else {
            *pts = pic->pts;
        }
    } else {
        *pts = pic->pts;
    }
    /* Step 2. A time the game supplied by hand (ptm, with ptm_state 2) takes over, once. */
    if (m->ptm_state == 2 && m->ptm >= 0) {
        *pts = m->ptm;
        m->ptm_state = 0;
        m->ptm = -1;
    }
    /* Step 3. The decode time is the picture's own. */
    *dts = pic->dts;
    /* Step 4. Pack the picture's details into one number: its kind (I, P or B) in bits 0-2, its structure (frame or
       field) from bit 3, repeat_first_field at bit 5, top_field_first at 6, progressive_frame at 7 and
       progressive_sequence at 8. */
    *flags = (((long)pic->progressive_sequence << 8 | (long)pic->repeat_first_field << 5)
              | ((long)pic->picture_structure << 3 | (long)pic->progressive_frame << 7))
             | ((long)pic->picture_coding_type | (long)pic->top_field_first << 6);
}

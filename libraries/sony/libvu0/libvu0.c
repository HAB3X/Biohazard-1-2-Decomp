// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libvu0 > libvu0.c */
/* From Kingdom Hearts' decomp (ethteck/kh1, used with the owner's permission): src/lib/libvu0.c.
   The functions below compile to the same bytes as Outbreak's. Everything else of the file is a declaration
   here, and its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "cri/common_8.h"
#include "sdk/libvu0.h"
#include "sdk/eeregs_3.h"

/* Works out the sine and cosine of an angle on the maths co-processor (VU0, a helper chip that does four sums at
   once), with a short sum of powers that is accurate enough for drawing. Only the library's own rotation functions
   call it. They leave their input in the co-processor's number slots (registers, named vf00 to vf31), and the answers
   stay there for them, which is why it is all assembly (the processor's own instructions).
   In: nothing through `t`, which the code never reads. The caller puts pi/2 minus the angle's size in vf06's first
   part (x) and, in the main processor's slot $7, whether the angle is below zero.
   Out: vf04.x is the angle's sine and vf04.y its cosine.
   What each group of instructions does:
   - la, lqc2: load the four fixed numbers of the sum (S5432) into vf05.
   - vmr32 to vmulx.yzw: keep the input (call it a) in vf04.x and a copy in vf06.w; put a times a in vf06.x; clear
     vf04's other parts (vf00 is always 0, 0, 0, 1).
   - vmulw to vaddx.x: build a, a^3, a^5, a^7, a^9 times their fixed numbers, one multiply by a^2 at a time, and add
     them into vf04.x. That sum is sin(a); a = pi/2 - |angle|, so it is cos(angle).
   - vaddx.xy: copy it into vf04.y as well (vf05 is now 0).
   - vmul.x to vaddq.x: work out sqrt(1 - cos^2), the size of the sine, into vf07.x.
   - bne to the end: give that the angle's sign from $7 and put it in vf04.x.
   Games: Both games.
   Versions: Japanese. */
// src: KH1ETHTECK src/lib/libvu0.c _sceVu0ecossin
void _sceVu0ecossin(f32 t)  {
    __asm__ __volatile__("          \n\
	la          $8,S5432       		\n\
	lqc2        vf05,0x0($8)        \n\
	vmr32.w     vf06,vf06           \n\
	vaddx.x     vf04,vf00,vf06      \n\
	vmul.x      vf06,vf06,vf06      \n\
	vmulx.yzw   vf04,vf04,vf00      \n\
	vmulw.xyzw  vf08,vf05,vf06      \n\
	vsub.xyzw   vf05,vf00,vf00      \n\
	vmulx.xyzw  vf08,vf08,vf06      \n\
	vmulx.xyz   vf08,vf08,vf06      \n\
	vaddw.x     vf04,vf04,vf08      \n\
	vmulx.xy    vf08,vf08,vf06      \n\
	vaddz.x     vf04,vf04,vf08      \n\
	vmulx.x     vf08,vf08,vf06      \n\
	vaddy.x     vf04,vf04,vf08      \n\
	vaddx.x     vf04,vf04,vf08      \n\
	vaddx.xy    vf04,vf05,vf04      \n\
	vmul.x      vf07,vf04,vf04      \n\
	vsubx.w     vf07,vf00,vf07      \n\
	vsqrt       Q,vf07w             \n\
	vwaitq                          \n\
	vaddq.x     vf07,vf00,Q         \n\
	bne	        $7,$0,.L_ecossin_01   \n\
	vaddx.x     vf04,vf05,vf07      \n\
	b	        .L_ecossin_02         \n\
.L_ecossin_01:                        \n\
	vsubx.x     vf04,vf05,vf07      \n\
.L_ecossin_02:                        \n\
	": : :"$7","$8");
}

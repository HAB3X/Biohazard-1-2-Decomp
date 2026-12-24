// cc: ee-gcc2.96 -O2
/* BOTH GAMES | libraries > sony > libkernl > func_001A8738.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/ntgui2eu/sdk/libkernel/func_001A8738.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#define D_00600D00 init_jk
#define D_00600D10 PIo2
#define func_001A8738 __kernel_rem_pio2f
#define func_001A9360 floorf
#define func_001A9438 scalbnf

typedef int __int32_t;

extern float func_001A9360 (float);

extern float func_001A9438 (float, int);

extern int func_001A8738 (float *, float *, int, int, int, const __int32_t *);

extern const int D_00600D00[];

extern const float D_00600D10[];

#define zero ((float)0.0)
#define one ((float)1.0)
#define two8 ((float)2.5600000000e+02)
#define twon8 ((float)3.9062500000e-03)

/* The C maths library's helper for sines and cosines of big angles (newlib's __kernel_rem_pio2f). It finds what is
   left of an angle after taking out whole quarter turns, using a long table of the digits of 2/pi so the answer stays
   exact however big the angle is.
   In: `x`, the angle split into pieces of 8 bits; `e0`, its scale; `nx`, how many pieces; `prec`, how exact the answer
   must be; `ipio2`, the digit table. Out: how many whole quarter turns were taken out, counted 0 to 7 (only
   the count's last three bits are kept); the remainder goes to `y`.
   Step map: (1) pick the digits needed; (2) multiply; (3) split off the whole quarter turns; (4) if the remainder is
   too close to zero to trust, take more digits and do it again; (5) turn what is left into the answer.
   Games: Both games.
   Versions: Japanese. */
// src: PES6 src/overlays/ntgui2eu/sdk/libkernel/func_001A8738.c func_001A8738
int func_001A8738(float *x, float *y, int e0, int nx, int prec, const __int32_t *ipio2)  {
        __int32_t jz,jx,jv,jp,jk,carry,n,iq[20],i,j,k,m,q0,ih;
        float z,fw,f[20],fq[20],q[20];
        /* Step 1. How many digits of 2/pi are needed for this precision, and where in the table to start. */
        jk = D_00600D00[prec];
        jp = jk;
        jx = nx-1;
        jv = (e0-3)/8; if(jv<0) jv=0;
        q0 = e0-8*(jv+1);
        j = jv-jx; m = jx+jk;
        /* Step 2. Multiply the angle's pieces by those digits, piece by piece. */
        for(i=0;i<=m;i++,j++) f[i] = (j<0)? zero : (float) ipio2[j];
        for (i=0;i<=jk;i++) {
            for(j=0,fw=0.0;j<=jx;j++) fw += x[j]*f[jx+i-j]; q[i] = fw;
        }
        jz = jk;
/* Step 3. Break the product into 8-bit pieces, and take out the whole quarter turns; `n` counts them. */
recompute:
        for(i=0,j=jz,z=q[jz];j>0;i++,j--) {
            fw = (float)((__int32_t)(twon8* z));
            iq[i] = (__int32_t)(z-two8*fw);
            z = q[j-1]+fw;
        }
        z = func_001A9438(z,(int)q0);
        z -= (float)8.0*func_001A9360(z*(float)0.125);
        n = (__int32_t) z;
        z -= (float)n;
        /* Is the remainder over a half? If so it is nearer the next quarter turn: count one more and flip the
           remainder (the pieces are subtracted from all-ones, with a carry). */
        ih = 0;
        if(q0>0) {
            i = (iq[jz-1]>>(8-q0)); n += i;
            iq[jz-1] -= i<<(8-q0);
            ih = iq[jz-1]>>(7-q0);
        }
        else if(q0==0) ih = iq[jz-1]>>8;
        else if(z>=(float)0.5) ih=2;
        if(ih>0) {
            n += 1; carry = 0;
            for(i=0;i<jz ;i++) {
                j = iq[i];
                if(carry==0) {
                    if(j!=0) {
                        carry = 1; iq[i] = 0x100- j;
                    }
                } else iq[i] = 0xff - j;
            }
            if(q0>0) {
                switch(q0) {
                case 1:
                   iq[jz-1] &= 0x7f; break;
                case 2:
                   iq[jz-1] &= 0x3f; break;
                }
            }
            if(ih==2) {
                z = one - z;
                if(carry!=0) z -= func_001A9438(one,(int)q0);
            }
        }
        /* Step 4. The remainder came out as exactly zero. If every low piece is zero the digits used were too few:
           take more and go back to step 3. */
        if(z==zero) {
            j = 0;
            for (i=jz-1;i>=jk;i--) j |= iq[i];
            if(j==0) {
                for(k=1;iq[jk-k]==0;k++);
                for(i=jz+1;i<=jz+k;i++) {
                    f[jx+i] = (float) ipio2[jv+i];
                    for(j=0,fw=0.0;j<=jx;j++) fw += x[j]*f[jx+i-j];
                    q[i] = fw;
                }
                jz += k;
                goto recompute;
            }
        }
        /* Step 5. Drop empty pieces from the end, or split the top piece if it is too big, so the pieces are tidy. */
        if(z==(float)0.0) {
            jz -= 1; q0 -= 8;
            while(iq[jz]==0) { jz--; q0-=8;}
        } else {
            z = func_001A9438(z,-(int)q0);
            if(z>=two8) {
                fw = (float)((__int32_t)(twon8*z));
                iq[jz] = (__int32_t)(z-two8*fw);
                jz += 1; q0 += 8;
                iq[jz] = (__int32_t) fw;
            } else iq[jz] = (__int32_t) z ;
        }
        /* Turn the pieces back into numbers with fractions. */
        fw = func_001A9438(one,(int)q0);
        for(i=jz;i>=0;i--) {
            q[i] = fw*(float)iq[i]; fw*=twon8;
        }
        /* Multiply by pi/2, held as a short table, to get the remainder in the angle's own units. */
        for(i=jz;i>=0;i--) {
            for(fw=0.0,k=0;k<=jp&&k<=jz-i;k++) fw += D_00600D10[k]*q[i+k];
            fq[jz-i] = fw;
        }
        /* Add the terms up in the way the precision asks for: one number, two, or three that together carry the full
           value. A flipped remainder is given a minus sign. */
        switch(prec) {
            case 0:
                fw = 0.0;
                for (i=jz;i>=0;i--) fw += fq[i];
                y[0] = (ih==0)? fw: -fw;
                break;
            case 1:
            case 2:
                fw = 0.0;
                for (i=jz;i>=0;i--) fw += fq[i];
                y[0] = (ih==0)? fw: -fw;
                fw = fq[0]-fw;
                for (i=1;i<=jz;i++) fw += fq[i];
                y[1] = (ih==0)? fw: -fw;
                break;
            case 3:
                for (i=jz;i>0;i--) {
                    fw = fq[i-1]+fq[i];
                    fq[i] += fq[i-1]-fw;
                    fq[i-1] = fw;
                }
                for (i=jz;i>1;i--) {
                    fw = fq[i-1]+fq[i];
                    fq[i] += fq[i-1]-fw;
                    fq[i-1] = fw;
                }
                for (fw=0.0,i=jz;i>=2;i--) fw += fq[i];
                if(ih==0) {
                    y[0] = fq[0]; y[1] = fq[1]; y[2] = fw;
                } else {
                    y[0] = -fq[0]; y[1] = -fq[1]; y[2] = -fw;
                }
        }
        return n&7;
}

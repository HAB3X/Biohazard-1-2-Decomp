// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > open source > newlib > newlib_8.c */
/* C library (newlib): reading formatted text (__svfscanf).
   From Dark Ages of the Rose's decomp (kira-502/dotr-decomp, CC0): src/sdk/newlib_8.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */


typedef unsigned int size_t;
typedef int wchar_t;
typedef long fpos_t;

struct __sbuf {
    unsigned char *_base;
    int _size;
};

typedef struct __sFILE {
    unsigned char *_p;
    int _r;
    int _w;
    short _flags;
    short _file;
    struct __sbuf _bf;
    int _lbfsize;
    void *_cookie;
    int (*_read)(void *_cookie, char *_buf, int _n);
    int (*_write)(void *_cookie, const char *_buf, int _n);
    fpos_t (*_seek)(void *_cookie, fpos_t _offset, int _whence);
    int (*_close)(void *_cookie);
    struct __sbuf _ub;
    unsigned char *_up;
    int _ur;
    unsigned char _ubuf[3];
    unsigned char _nbuf[1];
    struct __sbuf _lb;
    int _blksize;
    int _offset;
    void *_data;
} FILE;

extern const char D_002193E9[];
extern const short D_002199B0[];
extern const char D_002199D8[];

#define _ctype_ (D_002193E9 - 1)
#define basefix D_002199B0      /* the base a number gets when the format leaves it open */

int __srefill(FILE *fp);
int ungetc(int c, FILE *fp);
size_t fread(void *buf, size_t size, size_t count, FILE *fp);
char *__sccl(char *tab, char *fmt);
int sprintf(char *buf, const char *fmt, ...);
long strtol(const char *s, char **end, int base);
unsigned long strtoul();
long atol(const char *s);
double atof(const char *s);

/* Reads values out of a file's text following a pattern, such as "%d %s" for a whole number and then a word. It is the
   worker behind the C library's scanf family (newlib's __svfscanf).
   In: `fp`, the file; `fmt0`, the pattern; `ap0`, the places to store the values. Out: how many values were stored; -1
   when the input ran out before any was.
   Step map: 1 read the next pattern character; 2 read a "%" item's options and kind; 3 skip blanks in the input; 4
   read the value by kind (characters, a set of characters, a word, a whole number, a decimal number); 5 the two ways
   of stopping early.
   Marks on an item (`flags`, newlib's names): 0x01 long, 0x02 long double, 0x04 short, 0x08 read but do not store,
   0x10 an address (%p), 0x20 do not skip blanks first, 0x40 a sign may come next, 0x80 no digit read yet, 0x100 a
   "0x" may come next (whole numbers) or a decimal point may (decimal numbers), 0x200 a leading zero was read (whole
   numbers) or an exponent may come next (decimal numbers). Kinds of value (`c`): 0 raw characters, 1 a set of
   characters, 2 a word, 3 a whole number, 4 a decimal number. In the character table, 010 marks a blank.
   Name: newlib's own name, as Dark Ages of the Rose's decomp has it. sscanf calls it; the online web code
   (scehttp.c) reads numbers out of server replies with sscanf.
   Games: Both games.
   Versions: Japanese. */
// src: DOTR src/sdk/newlib_8.c __svfscanf
int __svfscanf(FILE *fp, const char *fmt0, void *ap0) {
  __builtin_va_list ap = ap0;
  register char *fmt = (char *) fmt0;
  register int c;
  register size_t width;
  register char *p;
  register int n;
  register int flags;
  register char *p0;
  int nassigned;
  int nread;
  int base = 0;
  int nbytes = 1;
  wchar_t wc;
  unsigned long (*ccfn) () = 0;
  char ccltab[256];
  char buf[(308+39+3)];
  char *lptr;
  short *sp;
  int *ip;
  float *flp;
  long double *ldp;
  double *dp;
  long *lp;
  nassigned = 0;
  nread = 0;
  for (;;)
    {
      /* Step 1. The next pattern character. The pattern's end finishes the job. */
      wc = *fmt;
      fmt += nbytes;
      if (wc == 0)
        return nassigned;
      /* A blank in the pattern matches any run of blanks in the input. */
      if (nbytes == 1 && ((_ctype_+1)[(unsigned)(wc)]&010))
        {
          for (;;)
            {
              if ((fp->_r <= 0 && __srefill(fp)))
                return nassigned;
              if (!((_ctype_+1)[(unsigned)(*fp->_p)]&010))
                break;
              nread++, fp->_r--, fp->_p++;
            }
          continue;
        }
      /* Any other character but "%" must appear in the input as it is. */
      if (wc != '%')
        goto literal;
      /* Step 2. A "%" item. Read its options: "*" (read but do not store), "l", "L" and "h" (the size of the place to
         store into) and a width in digits. Then its kind: d, i, o, u, x for whole numbers in various bases; e, f, g
         for decimal numbers; s for a word; "[" for a set of allowed characters; c for raw characters; p for an
         address; n to store how many characters have been read so far. */
      width = 0;
      flags = 0;
    again:
      c = *fmt++;
      switch (c)
        {
        case '%':
        literal:
          lptr = fmt - nbytes;
          for (n = 0; n < nbytes; ++n)
            {
              if ((fp->_r <= 0 && __srefill(fp)))
                goto input_failure;
              if (*fp->_p != *lptr)
                goto match_failure;
              fp->_r--, fp->_p++;
              nread++;
              ++lptr;
            }
          continue;
        case '*':
          flags |= 0x08;
          goto again;
        case 'l':
          flags |= 0x01;
          goto again;
        case 'L':
          flags |= 0x02;
          goto again;
        case 'h':
          flags |= 0x04;
          goto again;
        case '0':
        case '1':
        case '2':
        case '3':
        case '4':
        case '5':
        case '6':
        case '7':
        case '8':
        case '9':
          width = width * 10 + c - '0';
          goto again;
        case 'D':
          flags |= 0x01;
        case 'd':
          c = 3;
          ccfn = (unsigned long (*)())strtol;
          base = 10;
          break;
        case 'i':
          c = 3;
          ccfn = (unsigned long (*)())strtol;
          base = 0;
          break;
        case 'O':
          flags |= 0x01;
        case 'o':
          c = 3;
          ccfn = strtoul;
          base = 8;
          break;
        case 'u':
          c = 3;
          ccfn = strtoul;
          base = 10;
          break;
        case 'X':
        case 'x':
          flags |= 0x100;
          c = 3;
          ccfn = strtoul;
          base = 16;
          break;
        case 'E':
        case 'G':
        case 'e':
        case 'f':
        case 'g':
          c = 4;
          break;
        case 's':
          c = 2;
          break;
        case '[':
          fmt = __sccl (ccltab, fmt);
          flags |= 0x20;
          c = 1;
          break;
        case 'c':
          flags |= 0x20;
          c = 0;
          break;
        case 'p':
          flags |= 0x10 | 0x100;
          c = 3;
          ccfn = strtoul;
          base = 16;
          break;
        case 'n':
          if (flags & 0x08)
            continue;
          if (flags & 0x04)
            {
              sp = __builtin_va_arg(ap, short *);
              *sp = nread;
            }
          else if (flags & 0x01)
            {
              lp = __builtin_va_arg(ap, long *);
              *lp = nread;
            }
          else
            {
              ip = __builtin_va_arg(ap, int *);
              *ip = nread;
            }
          continue;
        case '\0':
          return (-1);
        default:
          if (((_ctype_+1)[(unsigned)(c)]&01))
            flags |= 0x01;
          c = 3;
          ccfn = (unsigned long (*)())strtol;
          base = 10;
          break;
        }
      /* Step 3. Make sure there is input. Every kind but raw characters and sets skips blanks first. */
      if ((fp->_r <= 0 && __srefill(fp)))
        goto input_failure;
      if ((flags & 0x20) == 0)
        {
          while (((_ctype_+1)[(unsigned)(*fp->_p)]&010))
            {
              nread++;
              if (--fp->_r > 0)
                fp->_p++;
              else
              if (__srefill (fp))
                goto input_failure;
            }
        }
      switch (c)
        {
        /* Step 4, kind c. Raw characters: exactly `width` of them (1 if not given). */
        case 0:
          if (width == 0)
            width = 1;
          if (flags & 0x08)
            {
              size_t sum = 0;
              for (;;)
                {
                  if ((n = fp->_r) < width)
                    {
                      sum += n;
                      width -= n;
                      fp->_p += n;
                      if (__srefill (fp))
                        {
                          if (sum == 0)
                            goto input_failure;
                          break;
                        }
                    }
                  else
                    {
                      sum += width;
                      fp->_r -= width;
                      fp->_p += width;
                      break;
                    }
                }
              nread += sum;
            }
          else
            {
              size_t r = fread ((void *) __builtin_va_arg(ap, char *), 1, width, fp);
              if (r == 0)
                goto input_failure;
              nread += r;
              nassigned++;
            }
          break;
        /* Kind "[". Characters for as long as they belong to the set. None at all is a mismatch. */
        case 1:
          if (width == 0)
            width = ~0;
          if (flags & 0x08)
            {
              n = 0;
              while (ccltab[*fp->_p])
                {
                  n++, fp->_r--, fp->_p++;
                  if (--width == 0)
                    break;
                  if ((fp->_r <= 0 && __srefill(fp)))
                    {
                      if (n == 0)
                        goto input_failure;
                      break;
                    }
                }
              if (n == 0)
                goto match_failure;
            }
          else
            {
              p0 = p = __builtin_va_arg(ap, char *);
              while (ccltab[*fp->_p])
                {
                  fp->_r--;
                  *p++ = *fp->_p++;
                  if (--width == 0)
                    break;
                  if ((fp->_r <= 0 && __srefill(fp)))
                    {
                      if (p == p0)
                        goto input_failure;
                      break;
                    }
                }
              n = p - p0;
              if (n == 0)
                goto match_failure;
              *p = 0;
              nassigned++;
            }
          nread += n;
          break;
        /* Kind s. A word: characters up to the next blank. */
        case 2:
          if (width == 0)
            width = ~0;
          if (flags & 0x08)
            {
              n = 0;
              while (!((_ctype_+1)[(unsigned)(*fp->_p)]&010))
                {
                  n++, fp->_r--, fp->_p++;
                  if (--width == 0)
                    break;
                  if ((fp->_r <= 0 && __srefill(fp)))
                    break;
                }
              nread += n;
            }
          else
            {
              p0 = p = __builtin_va_arg(ap, char *);
              while (!((_ctype_+1)[(unsigned)(*fp->_p)]&010))
                {
                  fp->_r--;
                  *p++ = *fp->_p++;
                  if (--width == 0)
                    break;
                  if ((fp->_r <= 0 && __srefill(fp)))
                    break;
                }
              *p = 0;
              nread += p - p0;
              nassigned++;
            }
          continue;
        /* Whole numbers. Collect the characters that can belong to a number in this base (a sign first, "0x" in front
           for base 16), then turn them into a number with strtol or strtoul and store it at the size asked for. */
        case 3:
          if (--width > sizeof (buf) - 2)
            width = sizeof (buf) - 2;
          width++;
          flags |= 0x40 | 0x80 | 0x200;
          for (p = buf; width; width--)
            {
              c = *fp->_p;
              switch (c)
                {
                case '0':
                  if (base == 0)
                    {
                      base = 8;
                      flags |= 0x100;
                    }
                  if (flags & 0x200)
                    flags &= ~(0x40 | 0x200 | 0x80);
                  else
                    flags &= ~(0x40 | 0x100 | 0x80);
                  goto ok;
                case '1':
                case '2':
                case '3':
                case '4':
                case '5':
                case '6':
                case '7':
                  base = basefix[base];
                  flags &= ~(0x40 | 0x100 | 0x80);
                  goto ok;
                case '8':
                case '9':
                  base = basefix[base];
                  if (base <= 8)
                    break;
                  flags &= ~(0x40 | 0x100 | 0x80);
                  goto ok;
                case 'A':
                case 'B':
                case 'C':
                case 'D':
                case 'E':
                case 'F':
                case 'a':
                case 'b':
                case 'c':
                case 'd':
                case 'e':
                case 'f':
                  if (base <= 10)
                    break;
                  flags &= ~(0x40 | 0x100 | 0x80);
                  goto ok;
                case '+':
                case '-':
                  if (flags & 0x40)
                    {
                      flags &= ~0x40;
                      goto ok;
                    }
                  break;
                case 'x':
                case 'X':
                  if (flags & 0x100 && p == buf + 1)
                    {
                      base = 16;
                      flags &= ~0x100;
                      goto ok;
                    }
                  break;
                }
              break;
            ok:
              *p++ = c;
              if (--fp->_r > 0)
                fp->_p++;
              else
              if (__srefill (fp))
                break;
            }
          if (flags & 0x80)
            {
              if (p > buf)
                (void) ungetc (*(char *)-- p, fp);
              goto match_failure;
            }
          c = ((char *) p)[-1];
          if (c == 'x' || c == 'X')
            {
              --p;
                         ungetc (c, fp);
            }
          if ((flags & 0x08) == 0)
            {
              unsigned long res;
              *p = 0;
              res = (*ccfn) (buf, (char **) ((void *)0), base);
              if (flags & 0x10)
                *(__builtin_va_arg(ap, void * *)) = (void *) (unsigned long) res;
              else if (flags & 0x04)
                {
                  sp = __builtin_va_arg(ap, short *);
                  *sp = res;
                }
              else if (flags & 0x01)
                {
                  lp = __builtin_va_arg(ap, long *);
                  *lp = res;
                }
              else
                {
                  ip = __builtin_va_arg(ap, int *);
                  *ip = res;
                }
              nassigned++;
            }
          nread += p - buf;
          break;
        /* Decimal numbers. Collect a sign, digits, one decimal point and one exponent part. Leading zeros are counted
           and dropped, with the exponent corrected to match, so that a long run of zeros cannot overflow the
           collecting area. Then atof turns the text into a number. */
        case 4:
        {
          long leading_zeroes;
          long zeroes, exp_adjust;
          char *exp_start;
          if (--width > sizeof (buf) - 2)
            width = sizeof (buf) - 2;
          width++;
          flags |= 0x40 | 0x80 | 0x100 | 0x200;
          zeroes = 0;
          exp_adjust = 0;
          for (p = buf; width; )
            {
              c = *fp->_p;
              switch (c)
                {
                case '0':
                  if (flags & 0x80)
                    {
                      flags &= ~0x40;
                      zeroes++;
                      goto fskip;
                    }
                case '1':
                case '2':
                case '3':
                case '4':
                case '5':
                case '6':
                case '7':
                case '8':
                case '9':
                  flags &= ~(0x40 | 0x80);
                  goto fok;
                case '+':
                case '-':
                  if (flags & 0x40)
                    {
                      flags &= ~0x40;
                      goto fok;
                    }
                  break;
                case '.':
                  if (flags & 0x100)
                    {
                      flags &= ~(0x40 | 0x100);
                      leading_zeroes = zeroes;
                      goto fok;
                    }
                  break;
                case 'e':
                case 'E':
                  if ((flags & (0x80 | 0x200)) == 0x200
                      || ((flags & 0x200) && zeroes))
                    {
                      if (! (flags & 0x100))
                        {
                          exp_adjust = zeroes - leading_zeroes;
                          exp_start = p;
                        }
                      flags =
                        (flags & ~(0x200 | 0x100)) |
                        0x40 | 0x80;
                      zeroes = 0;
                      goto fok;
                    }
                  break;
                }
              break;
            fok:
              *p++ = c;
              width--;
            fskip:
              ++nread;
              if (--fp->_r > 0)
                fp->_p++;
              else
              if (__srefill (fp))
                break;
            }
          if (zeroes)
            flags &= ~0x80;
          if (flags & 0x80)
            {
              if (flags & 0x200)
                {
                  while (p > buf)
                    {
                      ungetc (*(char *)-- p, fp);
                      --nread;
                    }
                  goto match_failure;
                }
              c = *(char *)-- p;
              --nread;
              if (c != 'e' && c != 'E')
                {
                  (void) ungetc (c, fp);
                  c = *(char *)-- p;
                  --nread;
                }
              (void) ungetc (c, fp);
            }
          if ((flags & 0x08) == 0)
            {
              double res;
              long new_exp;
              *p = 0;
              if ((flags & (0x100 | 0x200)) == 0x200)
                {
                  exp_adjust = zeroes - leading_zeroes;
                  new_exp = -exp_adjust;
                  exp_start = p;
                }
              else if (exp_adjust)
                new_exp = atol (exp_start + 1) - exp_adjust;
              if (exp_adjust)
                {
                  if (exp_start >= buf + sizeof (buf) - ((8 * sizeof (long) - 1) * 4 / 13 + 2))
                    exp_start = buf + sizeof (buf) - ((8 * sizeof (long) - 1) * 4 / 13 + 2) - 1;
                 sprintf (exp_start, D_002199D8 /* "e%ld" */, new_exp);
                }
              res = atof (buf);
              if (flags & 0x01)
                {
                  dp = __builtin_va_arg(ap, double *);
                  *dp = res;
                }
              else if (flags & 0x02)
                {
                  ldp = __builtin_va_arg(ap, long double *);
                  *ldp = res;
                }
              else
                {
                  flp = __builtin_va_arg(ap, float *);
                  *flp = res;
                }
              nassigned++;
            }
          break;
        }
        }
    }
/* Step 5. Input ran out: the count so far, or -1 when nothing was stored. A character that did not fit the pattern:
   the count so far. */
input_failure:
  return nassigned ? nassigned : -1;
match_failure:
  return nassigned;
}

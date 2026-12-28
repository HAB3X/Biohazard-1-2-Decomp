/* The part of tools/dev/difftest.py that runs the code: a small interpreter of the PS2's main processor (R5900).
 *
 * compare() runs the game's function and our compiled C on two machines that start alike: the same arguments, the same
 * made-up memory with the game's program in its place. Neither machine enters a function the code calls. The call is
 * written down with its arguments, and answered with a made-up result, the same on both sides. At the end the calls,
 * the memory each side wrote and the results are compared.
 *
 * After tools/dev/difftest.c of the original Outbreak decomp project (CC0), rewritten for this project.
 */
#include <math.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

typedef int8_t s8;
typedef uint8_t u8;
typedef int16_t s16;
typedef uint16_t u16;
typedef int32_t s32;
typedef uint32_t u32;
typedef int64_t s64;
typedef uint64_t u64;

/* The addresses Python shares (difftest.py: LOCAL, POINTERS). */
#define LOCAL 0x0A000000u        /* our compiled code and its own data are loaded from here on */
#define LOCAL_END 0x0B000000u
#define POINTERS 0x01000000u     /* made-up pointers point here */
#define RETURN_TO 0x0FFFFFF0u    /* the made-up caller of the function */
#define STACK_LOW 0x07E00000u
#define STACK_TOP 0x07F00000u
#define STACK_HIGH 0x08000000u

enum { PAGE = 4096, BUCKETS = 1024, MAX_CALLS = 3000, ARGS = 8, BUFFER_WORDS = 64, TRAIL = 12 };
enum { V0 = 2, A0 = 4, S0 = 16, GP = 28, SP = 29, FP = 30, RA = 31, F_RESULT = 0, F_ARG = 12 };

/* What a value in a register is (difftest.py: KINDS). */
enum { WORD, SIGNED_BYTE, BYTE, SIGNED_HALF, HALF, LONG, FLOAT, NOTHING };

/* How a run ended. */
enum { RUNNING, RETURNED, BROKE, ENDLESS, UNSUPPORTED };

/* What compare() says (difftest.py: SAME, DIFFERS and WHAT). */
enum { SAME, DIFFERS, NOT_COMPARABLE };
enum { NO_DIFFERENCE, OTHER_CALL, OTHER_ARGUMENT, OTHER_BUFFER, OTHER_MEMORY, OTHER_RESULT, OTHER_END };

typedef struct {
    u32 address, size;
    const u8 *bytes;
} Segment;

/* What is known of a function the code calls, from its C. */
typedef struct {
    u32 address;
    s32 variadic;
    s32 result;                  /* a kind */
    s32 int_args, float_args;
    s32 kinds[ARGS];             /* of the arguments in a0 to t3 */
    s32 sizes[ARGS];             /* bytes behind the argument when it is a pointer, else 0 */
} Prototype;

/* An instruction of ours that reaches small data through gp, and the address it is after. */
typedef struct {
    u32 pc, address;
} SmallData;

typedef struct {
    const Segment *segments;     /* a later one lies over an earlier one */
    s32 segment_count;
    const Prototype *prototypes; /* by address */
    s32 prototype_count;
    const SmallData *small_data; /* by pc */
    s32 small_data_count;
    const u32 *constants;        /* numbers the function tests its data against */
    s32 constant_count;
    u32 gp;
    u32 start, end;              /* the game's function */
    u32 our_start;               /* ours */
    u32 our_end;                 /* where everything of ours ends */
    s32 result;                  /* a kind */
    s32 max_steps;
} Setup;

typedef struct {
    u32 pc, target, v0, calls;
} Jump;

typedef struct {
    s32 verdict, what;
    s32 rounded;                 /* some numbers were only equal to within float rounding */
    u32 index;                   /* which call, or the address in memory */
    u32 callee, our_callee;
    s32 argument, word;          /* 0 to 7 is a0 to t3, 8 to 15 f12 to f19; the word of a buffer */
    u32 value, our_value;
    u32 pc, our_pc;              /* the instructions that made the difference */
    s32 ended, our_ended;
    u32 unsupported;             /* an instruction the interpreter does not know */
    s32 calls, our_calls;
    s32 jumps, our_jumps;
    Jump trail[TRAIL], our_trail[TRAIL];    /* the last jumps taken, the oldest first */
} Report;

typedef struct Page {
    struct Page *next;
    u32 number;
    u8 bytes[PAGE], written[PAGE];
    u32 writer[PAGE / 4];        /* the instruction that last wrote each word */
} Page;

typedef struct {
    u32 bytes[BUFFER_WORDS];
    u32 written[BUFFER_WORDS];   /* 0xFF for each byte this side wrote */
    u8 is_float[BUFFER_WORDS];
    s32 words;
} Buffer;

typedef struct {
    u32 callee, pc;
    u32 ints[ARGS], floats[ARGS];
    Buffer *buffers[ARGS];       /* what is behind an argument that points into the stack */
} Call;

typedef union {
    float number;
    u32 bits;
} Bits;

typedef struct {
    const Setup *setup;
    u32 seed;
    u8 stack_fill;
    u32 code_start, code_end;    /* what this machine runs itself; every other address is a function it calls */
    Page *pages[BUCKETS], *last;
    u64 r[32][2];
    u64 hi, lo, hi1, lo1;
    Bits f[32];
    float acc;
    int condition, calls_itself;
    u32 pc;
    s32 steps, ended;
    u32 unsupported;
    Call *calls;
    s32 call_count;
    Jump trail[TRAIL];
    s32 jumps;
} Machine;

/* ---- made-up memory ---- */

static u32 mix(u32 x) {
    x = (x ^ x >> 16) * 0x7FEB352Du;
    x = (x ^ x >> 15) * 0x846CA68Bu;
    return x ^ x >> 16;
}

static u32 constant(const Setup *setup, u32 key) {
    return setup->constants[mix(key) % setup->constant_count];
}

/* The word a run finds at an address nothing has written: often 0 or a small number, sometimes a pointer or a float. In
 * every other run nearly half of the words are the constants the function compares with, so that more branches run. */
static u32 made_up(const Machine *m, u32 key) {
    u32 kind = mix(key * 0x9E3779B1u + m->seed * 0x85EBCA6Bu + 1);
    u32 value = mix(kind + key);
    u32 part = kind % 100;
    Bits number;

    if (m->setup->constant_count && (m->seed & 1) && mix(value + 77) % 100 < 45) {
        switch (mix(value + 5) & 3) {
        case 0:
        case 1:
            return (constant(m->setup, value + 1) & 0xFF) | (constant(m->setup, value + 2) & 0xFF) << 8 |
                   (constant(m->setup, value + 3) & 0xFF) << 16 | constant(m->setup, value + 4) << 24;
        case 2:
            return (constant(m->setup, value + 1) & 0xFFFF) | constant(m->setup, value + 2) << 16;
        default:
            return constant(m->setup, value + 1);
        }
    }
    if (part < 28) return 0;
    if (part < 44) return value % 7 + 1;
    if (part < 50) return value & 0xFF;
    if (part < 62) return value & 0x07070707u & (value >> 8 | 0x03030303u);
    if (part < 76) return POINTERS + value % 0x40000 * 16;
    if (part < 80) return 0xFFFFFFFFu;
    if (part < 84) return value & 0x3FFF3FFFu;
    if (part < 97) {
        number.number = (float)((s32)(value % 20001) - 10000) * ((value >> 20 & 3) == 0 ? 0.0001f : 0.05f);
        return number.bits;
    }
    return value;
}

static int in_stack(u32 address) {
    return address >= STACK_LOW && address < STACK_HIGH;
}

static Page *new_page(const Machine *m, u32 number) {
    Page *page = calloc(1, sizeof *page);
    u32 base = number * PAGE;

    page->number = number;
    if (in_stack(base)) {
        memset(page->bytes, m->stack_fill, PAGE);
    } else {
        for (u32 at = 0; at < PAGE; at += 4) {
            u32 word = made_up(m, base + at);
            memcpy(page->bytes + at, &word, 4);
        }
    }
    for (s32 i = 0; i < m->setup->segment_count; i++) {
        const Segment *s = &m->setup->segments[i];
        u64 from = s->address > base ? s->address : base;
        u64 to = (u64)s->address + s->size < (u64)base + PAGE ? (u64)s->address + s->size : (u64)base + PAGE;
        if (from < to) memcpy(page->bytes + (from - base), s->bytes + (from - s->address), to - from);
    }
    return page;
}

static Page *page_at(Machine *m, u32 address) {
    u32 number = address / PAGE;
    Page **bucket = &m->pages[number % BUCKETS];

    if (m->last && m->last->number == number) return m->last;
    for (Page *page = *bucket; page; page = page->next)
        if (page->number == number) return m->last = page;
    m->last = new_page(m, number);
    m->last->next = *bucket;
    return *bucket = m->last;
}

static u64 load(Machine *m, u32 address, int size) {
    u64 value = 0;
    for (int i = 0; i < size; i++) value |= (u64)page_at(m, address + i)->bytes[(address + i) % PAGE] << 8 * i;
    return value;
}

static void store(Machine *m, u32 address, u64 value, int size) {
    for (int i = 0; i < size; i++) {
        Page *page = page_at(m, address + i);
        u32 at = (address + i) % PAGE;
        page->bytes[at] = value >> 8 * i;
        page->written[at] = 1;
        page->writer[at / 4] = m->pc;
    }
}

static u32 writer_of(Machine *m, u32 address) {
    return page_at(m, address)->writer[address % PAGE / 4];
}

/* Whether a word was last written from a float register (swc1): only then may it differ by float rounding. */
static int is_float(Machine *m, u32 address) {
    u32 pc = writer_of(m, address);
    return pc && load(m, pc, 4) >> 26 == 57;
}

/* ---- calls out of the function ---- */

static const Prototype *prototype_of(const Setup *setup, u32 address) {
    s32 low = 0, high = setup->prototype_count;
    while (low < high) {
        s32 middle = (low + high) / 2;
        if (setup->prototypes[middle].address < address) low = middle + 1;
        else high = middle;
    }
    return low < setup->prototype_count && setup->prototypes[low].address == address ? &setup->prototypes[low] : NULL;
}

/* The arguments a function without a prototype reads before it writes them, up to its first jump: bit n is a0 + n, bit
 * 8 + n is f12 + n. */
static u32 arguments_read(Machine *m, u32 callee) {
    u32 read = 0, written = 1, floats_written = 0, found = 0;

    for (u32 pc = callee; pc < callee + 0x400; pc += 4) {
        u32 w = load(m, pc, 4);
        u32 op = w >> 26, rs = w >> 21 & 31, rt = w >> 16 & 31, rd = w >> 11 & 31, sa = w >> 6 & 31, fn = w & 63;
        u32 reads = 1u << rs, writes = 0, freads = 0, fwrites = 0;

        if (op == 2 || op == 3 || (op == 0 && (fn == 8 || fn == 9)) || op == 28) break;
        if (op == 0) {
            writes = 1u << rd;
            if (fn < 4 || fn >= 56) reads = 1u << rt;
            else if (fn == 12 || fn == 13 || fn == 15 || fn == 16 || fn == 18) reads = 0;
            else if (fn != 17 && fn != 19) reads |= 1u << rt;
        } else if (op == 4 || op == 5 || op == 20 || op == 21 || op == 31 || (op >= 40 && op <= 46) || op == 63) {
            reads |= 1u << rt;
        } else if ((op >= 8 && op <= 15) || (op >= 24 && op <= 27) || op == 30 || (op >= 32 && op <= 39) || op == 55) {
            writes = 1u << rt;
            if (op == 15) reads = 0;
        } else if (op == 49) {
            fwrites = 1u << rt;
        } else if (op == 57) {
            freads = 1u << rt;
        } else if (op == 17) {
            reads = rs == 4 ? 1u << rt : 0;
            if (rs == 4) fwrites = 1u << rd;
            if (rs == 0) freads = 1u << rd, writes = 1u << rt;
            if (rs == 20) freads = 1u << rd, fwrites = 1u << sa;
            if (rs == 16) {
                int one_operand = fn >= 5 && fn <= 7;
                freads = (fn == 4 ? 0 : 1u << rd) | (one_operand || fn == 36 || fn == 48 ? 0 : 1u << rt);
                if (fn < 24 || fn == 28 || fn == 29 || fn == 36 || fn >= 40) fwrites = fn >= 48 ? 0 : 1u << sa;
            }
        } else if (op == 18 || op == 16) {
            reads = rs == 4 || rs == 5 || rs == 6 ? 1u << rt : 0;
        }
        read |= reads & ~written;
        found |= (freads & ~floats_written) >> F_ARG << ARGS;
        written |= writes;
        floats_written |= fwrites;
    }
    return (read >> A0 & 0xFF) | (found & 0xFF00);
}

static int in_program(const Setup *setup, u32 address) {
    for (s32 i = 0; i < setup->segment_count; i++)
        if (address - setup->segments[i].address < setup->segments[i].size) return 1;
    return 0;
}

static u32 arguments_used(Machine *m, u32 callee, const Prototype *p) {
    if (!in_program(m->setup, callee)) return 1;   /* a made-up function pointer: no code to read */
    if (!p) return arguments_read(m, callee);
    u32 used = ((1u << p->int_args) - 1) | ((1u << p->float_args) - 1) << ARGS;
    return p->variadic ? used : used | arguments_read(m, callee);
}

static Buffer *copy_buffer(Machine *m, u32 address, s32 size) {
    Buffer *b = calloc(1, sizeof *b);
    b->words = (size + 3) / 4 < BUFFER_WORDS ? (size + 3) / 4 : BUFFER_WORDS;
    for (s32 i = 0; i < b->words * 4 && i < size; i++) {
        u32 at = address + i;
        b->bytes[i / 4] |= (u32)load(m, at, 1) << i % 4 * 8;
        if (page_at(m, at)->written[at % PAGE]) b->written[i / 4] |= 0xFFu << i % 4 * 8;
    }
    if (address % 4 == 0)
        for (s32 i = 0; i < b->words; i++) b->is_float[i] = is_float(m, address + 4 * i);
    return b;
}

static u64 narrowed(u64 value, int kind) {
    switch (kind) {
    case SIGNED_BYTE: return (s64)(s8)value;
    case BYTE: return (u8)value;
    case SIGNED_HALF: return (s64)(s16)value;
    case HALF: return (u16)value;
    case LONG: return value;
    default: return (s64)(s32)value;
    }
}

/* A call out: write it down and answer with a made-up result. */
static void call_out(Machine *m, u32 callee) {
    const Prototype *p = prototype_of(m->setup, callee);

    if (m->call_count == MAX_CALLS) {
        m->ended = ENDLESS;
        return;
    }
    Call *c = &m->calls[m->call_count];
    c->callee = callee;
    c->pc = m->pc;
    for (int i = 0; i < ARGS; i++) {
        c->ints[i] = m->r[A0 + i][0];
        c->floats[i] = m->f[F_ARG + i].bits;
        s32 size = p ? p->sizes[i] : 4;
        c->buffers[i] = in_stack(c->ints[i]) && size ? copy_buffer(m, c->ints[i], size) : NULL;
    }
    u32 result = made_up(m, 0x5A000000u + m->call_count * 4);
    if ((mix(result + m->seed + m->call_count) & 3) == 0) result &= 1;       /* yes or no is the commonest answer */
    m->r[V0][0] = narrowed(result, p ? p->result : WORD);
    m->f[F_RESULT].number = (float)((s32)(mix(result + 77 + m->call_count) % 4001) - 2000) * 0.05f;
    m->call_count++;
}

/* ---- the processor ---- */

#define LARGEST 3.4028234e38f

/* The PS2's floats have no infinity, no NaN and nothing between 0 and the smallest normal number. */
static float ps2_float(float x) {
    Bits b = {x};
    u32 exponent = b.bits >> 23 & 0xFF;
    if (exponent == 0) b.bits &= 0x80000000u;
    else if (exponent == 0xFF) b.number = b.bits >> 31 ? -LARGEST : LARGEST;
    return b.number;
}

static void set(Machine *m, u32 reg, u64 value) {
    if (reg) m->r[reg][0] = value;
}

static void set32(Machine *m, u32 reg, u32 value) {
    set(m, reg, (s64)(s32)value);
}

static void divide(u32 a, u32 b, int is_signed, u64 *hi, u64 *lo) {
    u32 quotient, rest = a;
    if (b == 0) quotient = is_signed && (s32)a < 0 ? 1 : 0xFFFFFFFFu;
    else if (is_signed && b == 0xFFFFFFFFu) quotient = 0 - a, rest = 0;
    else if (is_signed) quotient = (s32)a / (s32)b, rest = (s32)a % (s32)b;
    else quotient = a / b, rest = a % b;
    *lo = (s64)(s32)quotient;
    *hi = (s64)(s32)rest;
}

static void multiply(Machine *m, u32 rd, u64 product, u64 *hi, u64 *lo) {
    *lo = (s64)(s32)product;
    *hi = (s64)(s32)(product >> 32);
    set(m, rd, *lo);
}

static u64 hi_and_lo(u64 hi, u64 lo) {
    return hi << 32 | (u32)lo;
}

/* Opcode 0. Returns 0 for an instruction it does not know; jumps are the caller's. */
static int run_special(Machine *m, u32 w) {
    u32 rs = w >> 21 & 31, rt = w >> 16 & 31, rd = w >> 11 & 31, sa = w >> 6 & 31;
    u64 s = m->r[rs][0], t = m->r[rt][0];

    switch (w & 63) {
    case 0: set32(m, rd, (u32)t << sa); break;
    case 2: set32(m, rd, (u32)t >> sa); break;
    case 3: set32(m, rd, (s32)t >> sa); break;
    case 4: set32(m, rd, (u32)t << (s & 31)); break;
    case 6: set32(m, rd, (u32)t >> (s & 31)); break;
    case 7: set32(m, rd, (s32)t >> (s & 31)); break;
    case 10: if (t == 0) set(m, rd, s); break;
    case 11: if (t != 0) set(m, rd, s); break;
    case 15: break;                                                          /* sync */
    case 16: set(m, rd, m->hi); break;
    case 17: m->hi = s; break;
    case 18: set(m, rd, m->lo); break;
    case 19: m->lo = s; break;
    case 20: set(m, rd, t << (s & 63)); break;
    case 22: set(m, rd, t >> (s & 63)); break;
    case 23: set(m, rd, (s64)t >> (s & 63)); break;
    case 24: multiply(m, rd, (s64)(s32)s * (s32)t, &m->hi, &m->lo); break;
    case 25: multiply(m, rd, (u64)(u32)s * (u32)t, &m->hi, &m->lo); break;
    case 26: divide(s, t, 1, &m->hi, &m->lo); break;
    case 27: divide(s, t, 0, &m->hi, &m->lo); break;
    case 32:
    case 33: set32(m, rd, (u32)s + (u32)t); break;
    case 34:
    case 35: set32(m, rd, (u32)s - (u32)t); break;
    case 36: set(m, rd, s & t); break;
    case 37: set(m, rd, s | t); break;
    case 38: set(m, rd, s ^ t); break;
    case 39: set(m, rd, ~(s | t)); break;
    case 42: set(m, rd, (s64)s < (s64)t); break;
    case 43: set(m, rd, s < t); break;
    case 44:
    case 45: set(m, rd, s + t); break;
    case 46:
    case 47: set(m, rd, s - t); break;
    case 56: set(m, rd, t << sa); break;
    case 58: set(m, rd, t >> sa); break;
    case 59: set(m, rd, (s64)t >> sa); break;
    case 60: set(m, rd, t << (sa + 32)); break;
    case 62: set(m, rd, t >> (sa + 32)); break;
    case 63: set(m, rd, (s64)t >> (sa + 32)); break;
    default: return 0;
    }
    return 1;
}

/* Opcode 28: the second multiplier, and the few 128-bit instructions compiled C uses to copy whole registers. */
static int run_mmi(Machine *m, u32 w) {
    u32 rs = w >> 21 & 31, rt = w >> 16 & 31, rd = w >> 11 & 31, sa = w >> 6 & 31, fn = w & 63;
    u64 s = m->r[rs][0], t = m->r[rt][0], s_high = m->r[rs][1], t_high = m->r[rt][1];

    switch (fn) {
    case 0: multiply(m, rd, hi_and_lo(m->hi, m->lo) + (s64)(s32)s * (s32)t, &m->hi, &m->lo); return 1;
    case 1: multiply(m, rd, hi_and_lo(m->hi, m->lo) + (u64)(u32)s * (u32)t, &m->hi, &m->lo); return 1;
    case 16: set(m, rd, m->hi1); return 1;
    case 17: m->hi1 = s; return 1;
    case 18: set(m, rd, m->lo1); return 1;
    case 19: m->lo1 = s; return 1;
    case 24: multiply(m, rd, (s64)(s32)s * (s32)t, &m->hi1, &m->lo1); return 1;
    case 25: multiply(m, rd, (u64)(u32)s * (u32)t, &m->hi1, &m->lo1); return 1;
    case 26: divide(s, t, 1, &m->hi1, &m->lo1); return 1;
    case 27: divide(s, t, 0, &m->hi1, &m->lo1); return 1;
    case 32: multiply(m, rd, hi_and_lo(m->hi1, m->lo1) + (s64)(s32)s * (s32)t, &m->hi1, &m->lo1); return 1;
    case 33: multiply(m, rd, hi_and_lo(m->hi1, m->lo1) + (u64)(u32)s * (u32)t, &m->hi1, &m->lo1); return 1;
    }
    if (!rd) return fn == 9 || fn == 41;
    if (fn == 9 && sa == 14) m->r[rd][0] = t, m->r[rd][1] = s;                               /* pcpyld */
    else if (fn == 41 && sa == 14) m->r[rd][0] = s_high, m->r[rd][1] = t_high;               /* pcpyud */
    else if (fn == 9 && sa == 18) m->r[rd][0] = s & t, m->r[rd][1] = s_high & t_high;        /* pand */
    else if (fn == 41 && sa == 18) m->r[rd][0] = s | t, m->r[rd][1] = s_high | t_high;       /* por */
    else return 0;
    return 1;
}

/* Opcode 17, less its branches. */
static int run_float(Machine *m, u32 w) {
    u32 rs = w >> 21 & 31, rt = w >> 16 & 31, fs = w >> 11 & 31, fd = w >> 6 & 31;
    Bits *to = &m->f[fd];
    float a = ps2_float(m->f[fs].number), b = ps2_float(m->f[rt].number);

    switch (rs) {
    case 0: set32(m, rt, m->f[fs].bits); return 1;
    case 2: set(m, rt, m->condition ? 0x800000 : 0); return 1;
    case 4: m->f[fs].bits = m->r[rt][0]; return 1;
    case 6: return 1;
    case 20:
        to->number = (float)(s32)m->f[fs].bits;
        return (w & 63) == 32;
    case 16: break;
    default: return 0;
    }
    switch (w & 63) {
    case 0: to->number = ps2_float(a + b); break;
    case 1: to->number = ps2_float(a - b); break;
    case 2: to->number = ps2_float(a * b); break;
    case 3: to->number = b == 0 ? (signbit(a) != signbit(b) ? -LARGEST : LARGEST) : ps2_float(a / b); break;
    case 4: to->number = sqrtf(fabsf(b)); break;
    case 5: to->bits = m->f[fs].bits & 0x7FFFFFFFu; break;
    case 6: to->bits = m->f[fs].bits; break;
    case 7: to->bits = m->f[fs].bits ^ 0x80000000u; break;
    case 22: to->number = b == 0 ? LARGEST : ps2_float(a / sqrtf(fabsf(b))); break;
    case 24: m->acc = ps2_float(a + b); break;
    case 25: m->acc = ps2_float(a - b); break;
    case 26: m->acc = ps2_float(a * b); break;
    case 28: to->number = ps2_float(m->acc + ps2_float(a * b)); break;
    case 29: to->number = ps2_float(m->acc - ps2_float(a * b)); break;
    case 30: m->acc = ps2_float(m->acc + ps2_float(a * b)); break;
    case 31: m->acc = ps2_float(m->acc - ps2_float(a * b)); break;
    case 36: to->bits = a >= 2147483648.0f ? 0x7FFFFFFF : a < -2147483648.0f ? 0x80000000u : (u32)(s32)a; break;
    case 40: to->number = a > b ? a : b; break;
    case 41: to->number = a < b ? a : b; break;
    case 48: m->condition = 0; break;
    case 50: m->condition = a == b; break;
    case 52: m->condition = a < b; break;
    case 54: m->condition = a <= b; break;
    default: return 0;
    }
    return 1;
}

/* The unaligned loads and stores: `size` bytes of a register (4 or 8) that lie on both sides of a boundary. The "left"
 * ones fill the register from its top byte down, the "right" ones from its bottom byte up. */
static void run_unaligned(Machine *m, u32 rt, u32 address, int size, int left, int is_store) {
    u32 base = address & ~(u32)(size - 1), at = address & (size - 1);
    u64 value = m->r[rt][0];

    for (u32 i = left ? 0 : at; i < (left ? at + 1 : (u32)size); i++) {
        int shift = 8 * (left ? size - 1 - at + i : i - at);
        if (is_store) store(m, base + i, value >> shift, 1);
        else value = (value & ~(0xFFull << shift)) | load(m, base + i, 1) << shift;
    }
    if (!is_store) set(m, rt, size == 4 ? (u64)(s64)(s32)value : value);
}

/* Everything that is not a jump or a branch. */
static int run_plain(Machine *m, u32 w) {
    u32 rs = w >> 21 & 31, rt = w >> 16 & 31;
    s64 immediate = (s16)w;
    u64 s = m->r[rs][0], t = m->r[rt][0];
    u32 address = (u32)s + (u32)immediate;

    if (rs == GP && m->pc >= LOCAL) {
        s32 low = 0, high = m->setup->small_data_count;
        while (low < high) {
            s32 middle = (low + high) / 2;
            if (m->setup->small_data[middle].pc < m->pc) low = middle + 1;
            else high = middle;
        }
        if (low < m->setup->small_data_count && m->setup->small_data[low].pc == m->pc)
            address = m->setup->small_data[low].address;
    }
    switch (w >> 26) {
    case 0: return run_special(m, w);
    case 8:
    case 9: set32(m, rt, address); break;
    case 10: set(m, rt, (s64)s < immediate); break;
    case 11: set(m, rt, s < (u64)immediate); break;
    case 12: set(m, rt, s & (u16)w); break;
    case 13: set(m, rt, s | (u16)w); break;
    case 14: set(m, rt, s ^ (u16)w); break;
    case 15: set32(m, rt, w << 16); break;
    case 17: return run_float(m, w);
    case 24:
    case 25: set(m, rt, s + immediate); break;
    case 26: run_unaligned(m, rt, address, 8, 1, 0); break;
    case 27: run_unaligned(m, rt, address, 8, 0, 0); break;
    case 28: return run_mmi(m, w);
    case 30:
        address &= ~15u;
        set(m, rt, load(m, address, 8));
        if (rt) m->r[rt][1] = load(m, address + 8, 8);
        break;
    case 31:
        address &= ~15u;
        store(m, address, t, 8);
        store(m, address + 8, m->r[rt][1], 8);
        break;
    case 32: set(m, rt, (s64)(s8)load(m, address, 1)); break;
    case 33: set(m, rt, (s64)(s16)load(m, address, 2)); break;
    case 34: run_unaligned(m, rt, address, 4, 1, 0); break;
    case 35: set32(m, rt, load(m, address, 4)); break;
    case 36: set(m, rt, load(m, address, 1)); break;
    case 37: set(m, rt, load(m, address, 2)); break;
    case 38: run_unaligned(m, rt, address, 4, 0, 0); break;
    case 39: set(m, rt, load(m, address, 4)); break;
    case 40: store(m, address, t, 1); break;
    case 41: store(m, address, t, 2); break;
    case 42: run_unaligned(m, rt, address, 4, 1, 1); break;
    case 43: store(m, address, t, 4); break;
    case 44: run_unaligned(m, rt, address, 8, 1, 1); break;
    case 45: run_unaligned(m, rt, address, 8, 0, 1); break;
    case 46: run_unaligned(m, rt, address, 4, 0, 1); break;
    case 47:
    case 51: break;                                                          /* cache, pref */
    case 49: m->f[rt].bits = load(m, address, 4); break;
    case 55: set(m, rt, load(m, address, 8)); break;
    case 57: store(m, address, m->f[rt].bits, 4); break;
    case 63: store(m, address, t, 8); break;
    default: return 0;
    }
    return 1;
}

/* What a jump or a branch does. Returns 0 when the instruction is neither. */
typedef struct {
    int taken, likely;           /* likely: when it is not taken, the instruction after it does not run */
    u32 target;
} Branch;

static int read_jump(Machine *m, u32 w, Branch *b) {
    u32 op = w >> 26, rt = w >> 16 & 31, fn = w & 63;
    s64 s = m->r[w >> 21 & 31][0], t = m->r[rt][0];
    int links = 0;

    b->likely = 0;
    b->taken = 1;
    b->target = m->pc + 4 + ((u32)(s16)w << 2);
    if (op == 0 && (fn == 8 || fn == 9)) {
        b->target = s;
        links = fn == 9;
    } else if (op == 2 || op == 3) {
        b->target = (m->pc & 0xF0000000u) | (w & 0x3FFFFFF) << 2;
        links = op == 3;
    } else if (op == 1 && rt < 4) {
        b->taken = rt & 1 ? s >= 0 : s < 0;
        b->likely = rt >= 2;
    } else if ((op >= 4 && op <= 7) || (op >= 20 && op <= 23)) {
        int which = op & 3;
        b->taken = which == 0 ? s == t : which == 1 ? s != t : which == 2 ? s <= 0 : s > 0;
        b->likely = op >= 20;
    } else if (op == 17 && (w >> 21 & 31) == 8) {
        b->taken = rt & 1 ? m->condition : !m->condition;
        b->likely = rt >= 2;
    } else {
        return 0;
    }
    if (links) {
        m->r[RA][0] = m->pc + 8;
        m->calls_itself = b->target == m->setup->start;
    }
    return 1;
}

static void run(Machine *m, u32 start, u8 *covered) {
    u32 next = start, after = start + 4;                     /* a jump's target comes after the instruction behind it */

    while (m->ended == RUNNING) {
        Branch b;
        u32 pc = next;
        next = after;
        after = next + 4;
        if (pc == RETURN_TO) {
            m->ended = RETURNED;
            return;
        }
        if (pc < m->code_start || pc >= m->code_end || (m->calls_itself && pc == m->setup->start)) {
            m->calls_itself = 0;
            call_out(m, pc);
            next = m->r[RA][0];
            after = next + 4;
            continue;
        }
        if (++m->steps > m->setup->max_steps) {
            m->ended = ENDLESS;
            return;
        }
        m->pc = pc;
        if (covered) covered[(pc - m->code_start) / 4] = 1;
        u32 w = load(m, pc, 4);
        if (read_jump(m, w, &b)) {
            if (b.taken) {
                after = b.target;
                m->trail[m->jumps++ % TRAIL] = (Jump){pc, b.target, m->r[V0][0], m->call_count};
            } else if (b.likely) {
                next = pc + 8;
                after = pc + 12;
            }
        } else if ((w & 0xFC00003F) == 13) {
            m->ended = BROKE;
        } else if (!run_plain(m, w)) {
            m->ended = UNSUPPORTED;
            m->unsupported = w;
        }
    }
}

/* ---- comparing ---- */

/* Two floats that differ by no more than the order of a sum's parts explains. */
static int close_floats(u32 a, u32 b) {
    Bits x, y;
    x.bits = a;
    y.bits = b;
    if (((a | b) & 0x7FFFFFFFu) == 0) return 1;
    if ((a >> 23 & 0xFF) == 0xFF || (b >> 23 & 0xFF) == 0xFF) return 0;
    float size = fmaxf(fabsf(x.number), fabsf(y.number));
    float apart = fabsf(x.number - y.number);
    return apart <= size * 2e-5f || apart < 1e-5f;
}

/* Our own copy of a constant or a string has another address than the game's: compare what is there, a string to its
 * end and anything else for 16 bytes. */
static int same_data(Machine *theirs, Machine *ours, u32 a, u32 b) {
    int text = 1;
    for (u32 i = 0; i < 16; i++) {
        u8 x = load(theirs, a + i, 1), y = load(ours, b + i, 1);
        if (x != y) return 0;
        if (i && text && !x) return 1;
        text &= x >= ' ' || x == '\n';
    }
    return 1;
}

static int same_word(Machine *theirs, Machine *ours, u32 a, u32 b, int floats, Report *report) {
    if (a == b) return 1;
    if (in_stack(a) && in_stack(b)) return 1;                      /* the two may lay out their stacks apart */
    if (b >= LOCAL && b < ours->setup->our_end) return same_data(theirs, ours, a, b);
    if (floats && close_floats(a, b)) {
        report->rounded = 1;
        return 1;
    }
    return 0;
}

static int differs(Report *report, int what, u32 value, u32 our_value) {
    report->verdict = DIFFERS;
    report->what = what;
    report->value = value;
    report->our_value = our_value;
    return 1;
}

static int buffers_differ(Machine *theirs, Machine *ours, const Buffer *a, const Buffer *b, Report *report) {
    for (s32 i = 0; i < a->words; i++) {
        u32 mask = a->written[i], x = a->bytes[i] & mask, y = b->bytes[i] & mask;
        report->word = i;
        if (!same_word(theirs, ours, x, y, mask == 0xFFFFFFFFu && (a->is_float[i] || b->is_float[i]), report))
            return differs(report, OTHER_BUFFER, x, y);
    }
    return 0;
}

static int calls_differ(Machine *theirs, Machine *ours, Report *report) {
    s32 most = theirs->call_count > ours->call_count ? theirs->call_count : ours->call_count;

    for (s32 n = 0; n < most; n++) {
        const Call *a = n < theirs->call_count ? &theirs->calls[n] : NULL;
        const Call *b = n < ours->call_count ? &ours->calls[n] : NULL;
        report->index = n;
        report->callee = a ? a->callee : 0;
        report->our_callee = b ? b->callee : 0;
        report->pc = a ? a->pc : 0;
        report->our_pc = b ? b->pc : 0;
        if (!a || !b || a->callee != b->callee) return differs(report, OTHER_CALL, report->callee, report->our_callee);

        const Prototype *p = prototype_of(theirs->setup, a->callee);
        u32 used = arguments_used(theirs, a->callee, p);
        for (int i = 0; i < ARGS; i++) {
            u32 x = narrowed(a->ints[i], p ? p->kinds[i] : WORD), y = narrowed(b->ints[i], p ? p->kinds[i] : WORD);
            report->argument = i;
            if (!(used >> i & 1)) continue;
            if (!same_word(theirs, ours, x, y, 0, report)) return differs(report, OTHER_ARGUMENT, x, y);
            if (a->buffers[i] && b->buffers[i] &&
                buffers_differ(theirs, ours, a->buffers[i], b->buffers[i], report))
                return 1;
        }
        for (int i = 0; i < ARGS; i++) {
            report->argument = ARGS + i;
            if ((used >> (ARGS + i) & 1) && !same_word(theirs, ours, a->floats[i], b->floats[i], 1, report))
                return differs(report, OTHER_ARGUMENT, a->floats[i], b->floats[i]);
        }
    }
    return 0;
}

/* Everything either side wrote outside its stack and our own data. */
static int memory_differs(Machine *theirs, Machine *ours, Report *report) {
    Machine *sides[2] = {theirs, ours};

    for (int side = 0; side < 2; side++) {
        for (int bucket = 0; bucket < BUCKETS; bucket++) {
            for (Page *page = sides[side]->pages[bucket]; page; page = page->next) {
                u32 base = page->number * PAGE;
                if (in_stack(base) || (base >= LOCAL && base < LOCAL_END)) continue;
                for (u32 at = 0; at < PAGE; at += 4) {
                    static const u8 untouched[4];
                    u32 address = base + at;
                    if (!memcmp(page->written + at, untouched, 4)) continue;
                    u32 x = load(theirs, address, 4), y = load(ours, address, 4);
                    int floats = is_float(theirs, address) || is_float(ours, address);
                    if (same_word(theirs, ours, x, y, floats, report)) continue;
                    report->index = address;
                    report->pc = writer_of(theirs, address);
                    report->our_pc = writer_of(ours, address);
                    return differs(report, OTHER_MEMORY, x, y);
                }
            }
        }
    }
    return 0;
}

static int results_differ(Machine *theirs, Machine *ours, Report *report) {
    int kind = theirs->setup->result;
    u64 x = narrowed(theirs->r[V0][0], kind), y = narrowed(ours->r[V0][0], kind);

    if (kind == NOTHING) return 0;
    if (kind == FLOAT) x = theirs->f[F_RESULT].bits, y = ours->f[F_RESULT].bits;
    if (same_word(theirs, ours, x, y, kind == FLOAT, report) && (kind != LONG || x == y)) return 0;
    return differs(report, OTHER_RESULT, x, y);
}

/* ---- one run ---- */

static Machine *new_machine(const Setup *setup, u32 seed, u32 start, u32 end, const u32 *ints, const float *floats) {
    static const u8 fills[4] = {0x00, 0x41, 0x01, 0x43};     /* the stack's old contents, to show a local never set */
    Machine *m = calloc(1, sizeof *m);

    m->setup = setup;
    m->seed = seed;
    m->stack_fill = fills[seed & 3];
    m->code_start = start;
    m->code_end = end;
    m->calls = calloc(MAX_CALLS, sizeof *m->calls);
    for (int i = 0; i < ARGS; i++) {
        set32(m, A0 + i, ints[i]);
        m->f[F_ARG + i].number = floats[i];
        set32(m, S0 + i, 0x11110000 + i);
    }
    set32(m, FP, 0x1111001E);
    set32(m, GP, setup->gp);
    set32(m, SP, STACK_TOP);
    set32(m, RA, RETURN_TO);
    return m;
}

static void free_machine(Machine *m) {
    for (int i = 0; i < BUCKETS; i++) {
        while (m->pages[i]) {
            Page *page = m->pages[i];
            m->pages[i] = page->next;
            free(page);
        }
    }
    for (s32 n = 0; n < m->call_count; n++)
        for (int i = 0; i < ARGS; i++) free(m->calls[n].buffers[i]);
    free(m->calls);
    free(m);
}

static s32 copy_trail(const Machine *m, Jump *to) {
    s32 count = m->jumps < TRAIL ? m->jumps : TRAIL;
    for (s32 i = 0; i < count; i++) to[i] = m->trail[(m->jumps - count + i) % TRAIL];
    return count;
}

/* Runs both functions once with the made-up memory number `seed`. covered: a byte per instruction of the game's. */
void compare(const Setup *setup, u32 seed, const u32 *ints, const float *floats, u8 *covered, Report *report) {
    Machine *theirs = new_machine(setup, seed, setup->start, setup->end, ints, floats);
    Machine *ours = new_machine(setup, seed, LOCAL, setup->our_end, ints, floats);

    memset(report, 0, sizeof *report);
    run(theirs, setup->start, covered);
    run(ours, setup->our_start, NULL);
    report->ended = theirs->ended;
    report->our_ended = ours->ended;
    report->unsupported = theirs->ended == UNSUPPORTED ? theirs->unsupported : ours->unsupported;
    report->calls = theirs->call_count;
    report->our_calls = ours->call_count;
    report->jumps = copy_trail(theirs, report->trail);
    report->our_jumps = copy_trail(ours, report->our_trail);
    if (theirs->ended == UNSUPPORTED || ours->ended == UNSUPPORTED ||
        (theirs->ended == ENDLESS && ours->ended == ENDLESS)) {
        report->verdict = NOT_COMPARABLE;
    } else if (!calls_differ(theirs, ours, report)) {
        report->pc = theirs->pc;
        report->our_pc = ours->pc;
        if (theirs->ended != ours->ended) differs(report, OTHER_END, theirs->ended, ours->ended);
        else if (!memory_differs(theirs, ours, report)) results_differ(theirs, ours, report);
    }
    free_machine(theirs);
    free_machine(ours);
}

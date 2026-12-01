// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDFA28.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BA0090 X509_NAME_ENTRY_free
#define func_00BB3380 ERR_put_error
#define func_00BD9B10 sk_insert
#define func_00BDDEB8 func_0070D3D8
#define func_00BDFA28 X509_NAME_add_entry

typedef struct stack_st {
    int num;
    char **data;
    unsigned char reserved_08[12];
} STACK;
extern int func_00BD9B10(STACK *sk, char *data, int where);
extern void func_00BB3380(int lib, int func, int reason, char *file, int line);
typedef struct X509_name_entry_st {
    unsigned char reserved_00[12];
    int set;
} X509_NAME_ENTRY;
typedef struct X509_name_st {
    unsigned char reserved_00[4];
    STACK *entries;
    int modified;
    unsigned char reserved_0c[12];
} X509_NAME;
extern X509_NAME_ENTRY *func_00BDDEB8(X509_NAME_ENTRY *ne);
extern void func_00BA0090(X509_NAME_ENTRY *a);


// src: PES6 src/overlays/https/func_00BDFA28.c func_00BDFA28
int func_00BDFA28(X509_NAME *name, X509_NAME_ENTRY *ne, int loc, int set) {
    X509_NAME_ENTRY *new_name = (void *)0;
    int n;
    int i;
    int inc;
    STACK *sk;
    if (name == ((void *)0))
        return 0;
    sk = name->entries;
    n = sk->num;
    if (loc > n)
        loc = n;
    else if (loc < 0)
        loc = n;
    name->modified = 1;
    if (set == (-1)) {
        if (loc == 0) {
            set = 0;
            inc = 1;
        } else {
            set = ((X509_NAME_ENTRY *)sk->data[loc - 1])->set;
            inc = 0;
        }
    } else {
        if (loc >= n) {
            if (loc != 0)
                set = ((X509_NAME_ENTRY *)sk->data[loc - 1])->set + 1;
            else
                set = 0;
        } else
            set = ((X509_NAME_ENTRY *)sk->data[loc])->set;
        inc = (set == 0) ? (1) : (0);
    }
    if ((new_name = func_00BDDEB8(ne)) == ((void *)0))
        goto err;
    new_name->set = set;
    if (!func_00BD9B10(sk, (char *)new_name, loc)) {
        func_00BB3380(11, 227, 1 | 32, (void *)0, 0);
        goto err;
    }
    if (inc) {
        n = sk->num;
        for (i = loc + 1; i < n; i++)
            ((X509_NAME_ENTRY *)sk->data[i - 1])->set += 1;
    }
    return 1;
err:
    if (new_name != ((void *)0))
        func_00BA0090(new_name);

    return 0;
}

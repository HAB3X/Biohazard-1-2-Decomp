/* Declarations for the web and secure-connection code in the game's network programs: the names, record layouts and
   function lists that its files share.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
/* NETHTTP.BIN: RCOM's global data, which get_common_global returns. Only the members this overlay's C reaches; those
   named are named by the functions that read and set them. */
#ifndef NETHTTP_SSLC_COMMON_GLOBAL_H
#define NETHTTP_SSLC_COMMON_GLOBAL_H

struct BnMeMeth;
struct stack_st;

struct CommonGlobal {
    /* 0x00 */ struct stack_st *bio_ex_meth;      /* the registry of BIO extra data */
    /* 0x04 */ void *err_strings;                 /* the table ERR_free_strings frees */
    /* 0x08 */ char unk_08[0x4];
    /* 0x0C */ struct BnMeMeth *(*bn_me_default)(void); /* the method of a context created without one */
    /* 0x10 */ char unk_10[0xC];
    /* 0x1C */ int des_check_key;                 /* set: des_set_key refuses keys of bad parity and weak keys */
    /* 0x20 */ void *(*dsa_new)(void);            /* the default DSA method */
    /* 0x24 */ void (*dsa_free)();
    /* 0x28 */ int (*dsa_size)();
    /* 0x2C */ int (*dsa_sign_setup)();
    /* 0x30 */ int (*dsa_sign)();
    /* 0x34 */ int (*dsa_verify)();
    /* 0x38 */ int (*dsa_params_dup)();
};

struct CommonGlobal *get_common_global(void);

#endif

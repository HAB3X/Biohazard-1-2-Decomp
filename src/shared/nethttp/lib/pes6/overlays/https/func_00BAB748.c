// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAB748.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00B9FA40 i2d_X509_NAME
#define func_00B9FC88 d2i_X509_NAME
#define func_00B9FF40 X509_NAME_new
#define func_00B9FFD8 X509_NAME_free
#define func_00BAB380 sslcert_get_serialNumber_info
#define func_00BAB3E8 sslcert_do_application_verify_cb
#define func_00BAB418 sslcert_do_verify_cb
#define func_00BAB4F0 sslcert_get_notAfter_info
#define func_00BAB558 sslcert_get_notBefore_info
#define func_00BAB5C0 sslcert_name_get_info
#define func_00BAB640 sslcert_name_entry_get_info
#define func_00BAB6A8 sslcert_store_set_verify_cb
#define func_00BAB6B8 sslcert_do_d2i_PublicKey
#define func_00BAB748 SSLCERT_normal_setup
#define func_00BABAF0 sslcert_set_clear
#define func_00BABB08 SSLCERT_set_flag
#define func_00BABB38 SSLCERT_set_field
#define func_00BAE730 d2i_PrivateKey
#define func_00BBAB90 func_006EBA40
#define func_00BD9820 SSL_EVP_PKEY_new
#define func_00BD9840 SSL_EVP_PKEY_reference_inc
#define func_00BD9888 SSL_EVP_PKEY_free
#define func_00BDCB58 X509_subject_name_cmp
#define func_00BDCB80 X509_get_issuer_name
#define func_00BDCB90 X509_get_subject_name
#define func_00BDCBB0 X509_NAME_cmp
#define func_00BDCCF0 X509_NAME_hash
#define func_00BDCE40 X509_get_pubkey
#define func_00BDD018 X509_get_version
#define func_00BDD058 X509_get_signature_type
#define func_00BDD3B0 X509_STORE_new
#define func_00BDD498 X509_STORE_free
#define func_00BDD660 X509_STORE_get_by_subject
#define func_00BDD9C0 X509_STORE_CTX_get_ex_new_index
#define func_00BDDA10 X509_STORE_CTX_cleanup_ex_data
#define func_00BDDA58 X509_STORE_CTX_set_ex_data
#define func_00BDDA78 X509_STORE_CTX_get_ex_data
#define func_00BDDA98 X509_STORE_CTX_new
#define func_00BDDAE8 X509_STORE_CTX_init
#define func_00BDDB68 X509_STORE_CTX_free
#define func_00BDDBA0 X509_STORE_CTX_cleanup
#define func_00BDDC10 X509_STORE_CTX_get_error
#define func_00BDDC18 X509_STORE_CTX_set_error
#define func_00BDDC20 X509_STORE_CTX_get_error_depth
#define func_00BDDC28 X509_STORE_CTX_get_current_cert
#define func_00BDDC30 X509_check_private_key
#define func_00BDDDC0 X509_verify
#define func_00BDDE28 d2i_X509_CRL_bio
#define func_00BDDEE8 X509_digest
#define func_00BDE028 X509_STORE_set_default_paths
#define func_00BDE0B8 X509_STORE_load_locations
#define func_00BDF7C8 X509_NAME_get_entry_count
#define func_00BDF8E0 X509_NAME_get_entry
#define func_00BE2EC8 i2d_X509
#define func_00BE2FA8 d2i_X509
#define func_00BE31C8 X509_new
#define func_00BE3260 X509_reference_inc
#define func_00BE3280 X509_free
#include "pes6/rcom_certificate.h"
extern void func_00BABAF0(void);
extern s32 func_00BABB08(s32 slot, s32 enabled);
extern s32 func_00BABB38(s32 slot, RcomApiFunction function);
extern X509 * func_00BE31C8(void);
extern void func_00BE3280(X509 *cert);
extern s32 func_00BDDDC0(X509 *cert, EVP_PKEY *key);
extern s32 func_00BDDEE8(X509 *cert, EVP_MD *type, u8 *digest, u32 *length);
extern s32 func_00BE2EC8(X509 *cert, u8 **out);
extern X509 * func_00BE2FA8(X509 **cert, u8 **input, long length);
extern s32 func_00BE3260(X509 *cert);
extern void func_00BDD058(void);
extern s32 func_00BDCB58(X509 *a, X509 *b);
extern X509_NAME * func_00BDCB80(X509 *cert);
extern X509_NAME * func_00BDCB90(X509 *cert);
extern EVP_PKEY * func_00BDCE40(X509 *cert);
extern void func_00BAB380(void);
extern void func_00BAB4F0(void);
extern void func_00BAB558(void);
extern X509_NAME * func_00B9FF40(void);
extern void func_00B9FFD8(X509_NAME *name);
extern X509_NAME * func_0070D3A8(X509_NAME *name);
extern unsigned long func_00BDCCF0(X509_NAME *name);
extern s32 func_00BDCBB0(X509_NAME *a, X509_NAME *b);
extern X509_NAME * func_00B9FC88(X509_NAME **name, u8 **input, long length);
extern s32 func_00B9FA40(X509_NAME *name, u8 **out);
extern void func_00BAB5C0(void);
extern s32 func_00BDF7C8(X509_NAME *name);
extern X509_NAME_ENTRY * func_00BDF8E0(X509_NAME *name, s32 index);
extern void func_00BAB640(void);
extern s32 func_00BDD660(X509_STORE_CTX *ctx, s32 type, X509_NAME *name, X509_OBJECT *out);
extern s32 func_00BAB3E8(SSL *ssl, RcomCertificateChain *chain, RcomChainCallback callback);
extern s32 func_00BAB418(SSL *ssl, RcomCertificateChain *chain, X509_STORE *store, RcomVerifyCallback verify, void *argument, s64 *error);
extern s32 func_00BDDC30(X509 *cert, EVP_PKEY *key);
extern X509 * func_00BBAB90(RcomFile *file, X509 **cert, RcomPasswordCallback password);
extern X509 * func_00BDDE28(BIO *bio, X509 **cert);
extern X509_STORE * func_00BDD3B0(void);
extern void func_00BDD498(X509_STORE *store);
extern s32 func_00BDE0B8(X509_STORE *store, char *file, char *directory);
extern s32 func_00BDE028(X509_STORE *store);
extern s32 func_00BAB6A8(void *context, s32 value);
extern X509_STORE_CTX * func_00BDDA98(void);
extern void func_00BDDAE8(X509_STORE_CTX *ctx, X509_STORE *store, X509 *cert, STACK *chain);
extern void func_00BDDB68(X509_STORE_CTX *ctx);
extern void func_00BDDBA0(X509_STORE_CTX *ctx);
extern int func_00BDD9C0(long, char *, int (*)(), int (*)(), void (*)());
extern s32 func_00BDDA10(void);
extern s32 func_00BDDA58(X509_STORE_CTX *ctx, s32 index, char *value);
extern char * func_00BDDA78(X509_STORE_CTX *ctx, s32 index);
extern s32 func_00BDDC10(X509_STORE_CTX *ctx);
extern void func_00BDDC18(X509_STORE_CTX *ctx, s32 error);
extern s32 func_00BDDC20(X509_STORE_CTX *ctx);
extern X509 * func_00BDDC28(X509_STORE_CTX *ctx);
extern EVP_PKEY * func_00BAE730(s32 type, EVP_PKEY **key, u8 **input, long length);
extern void func_00BD9820(void);
extern void func_00BD9888(void);
extern EVP_PKEY * func_00BAB6B8(s32 type, EVP_PKEY **out, u8 **input, long length);
extern void func_00BD9840(void);
extern void func_00BDD018(void);


// src: PES6 src/overlays/https/func_00BAB748.c func_00BAB748
s32 func_00BAB748(void) {
    func_00BABAF0();
    func_00BABB08(0, 1);
    func_00BABB08(1, 1);
    func_00BABB38(1, (RcomApiFunction)func_00BE31C8);
    func_00BABB38(2, (RcomApiFunction)func_00BE3280);
    func_00BABB38(3, (RcomApiFunction)func_00BDDDC0);
    func_00BABB38(4, (RcomApiFunction)func_00BDDEE8);
    func_00BABB38(5, (RcomApiFunction)func_00BE2EC8);
    func_00BABB38(6, (RcomApiFunction)func_00BE2FA8);
    func_00BABB38(7, (RcomApiFunction)func_00BE3260);
    func_00BABB38(8, func_00BDD058);
    func_00BABB38(9, (RcomApiFunction)func_00BDCB58);
    func_00BABB38(10, (RcomApiFunction)func_00BDCB80);
    func_00BABB38(0xb, (RcomApiFunction)func_00BDCB90);
    func_00BABB38(0xc, (RcomApiFunction)func_00BDCE40);
    func_00BABB38(0xd, func_00BAB380);
    func_00BABB38(0xe, func_00BAB4F0);
    func_00BABB38(0xf, func_00BAB558);
    func_00BABB38(0x10, (RcomApiFunction)func_00B9FF40);
    func_00BABB38(0x11, (RcomApiFunction)func_00B9FFD8);
    func_00BABB38(0x12, (RcomApiFunction)func_0070D3A8);
    func_00BABB38(0x13, (RcomApiFunction)func_00BDCCF0);
    func_00BABB38(0x15, (RcomApiFunction)func_00BDCBB0);
    func_00BABB38(0x16, (RcomApiFunction)func_00B9FC88);
    func_00BABB38(0x1f, (RcomApiFunction)func_00B9FA40);
    func_00BABB38(0x17, func_00BAB5C0);
    func_00BABB38(0x18, (RcomApiFunction)func_00BDF7C8);
    func_00BABB38(0x19, (RcomApiFunction)func_00BDF8E0);
    func_00BABB38(0x1a, func_00BAB640);
    func_00BABB38(0x1b, (RcomApiFunction)func_00BDD660);
    func_00BABB38(0x1d, (RcomApiFunction)func_00BAB3E8);
    func_00BABB38(0x1e, (RcomApiFunction)func_00BAB418);
    func_00BABB38(0x20, (RcomApiFunction)func_00BDDC30);
    func_00BABB38(0x21, (RcomApiFunction)func_00BBAB90);
    func_00BABB38(0x22, (RcomApiFunction)func_00BDDE28);
    func_00BABB38(0x23, (RcomApiFunction)func_00BDD3B0);
    func_00BABB38(0x24, (RcomApiFunction)func_00BDD498);
    func_00BABB38(0x25, (RcomApiFunction)func_00BDE0B8);
    func_00BABB38(0x26, (RcomApiFunction)func_00BDE028);
    func_00BABB38(0x27, (RcomApiFunction)func_00BAB6A8);
    func_00BABB38(0x28, (RcomApiFunction)func_00BDDA98);
    func_00BABB38(0x29, (RcomApiFunction)func_00BDDAE8);
    func_00BABB38(0x2a, (RcomApiFunction)func_00BDDB68);
    func_00BABB38(0x2b, (RcomApiFunction)func_00BDDBA0);
    func_00BABB38(0x2c, (RcomApiFunction)func_00BDD9C0);
    func_00BABB38(0x2d, (RcomApiFunction)func_00BDDA10);
    func_00BABB38(0x2e, (RcomApiFunction)func_00BDDA58);
    func_00BABB38(0x2f, (RcomApiFunction)func_00BDDA78);
    func_00BABB38(0x30, (RcomApiFunction)func_00BDDC10);
    func_00BABB38(0x31, (RcomApiFunction)func_00BDDC18);
    func_00BABB38(0x32, (RcomApiFunction)func_00BDDC20);
    func_00BABB38(0x3b, (RcomApiFunction)func_00BDDC28);
    func_00BABB38(0x33, (RcomApiFunction)func_00BAE730);
    func_00BABB38(0x34, func_00BD9820);
    func_00BABB38(0x35, func_00BD9888);
    func_00BABB38(0x36, (RcomApiFunction)func_00BAB6B8);
    func_00BABB38(0x37, func_00BD9840);
    func_00BABB38(0x38, func_00BDD018);
    return 1;
}

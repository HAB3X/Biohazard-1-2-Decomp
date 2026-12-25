// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US ONLY | libraries > rsa > sslc > copy in netdnas > evp_by_object_f1.c */
/* netdnas (File 1): the two lookups that take an ASN.1 object identifier instead of its number: turn the object into
   its number with func_006E8388 (OBJ_obj2nid), then look the digest or the cipher up by number. File 2's overlay builds
   these from the library list.
   It runs during the DNAS check (Sony's online disc check, which runs before the game goes online).
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese; the USA release also has it. */

typedef struct ASN1_OBJECT ASN1_OBJECT;

extern int func_006E8388(ASN1_OBJECT *obj);
extern void *func_006E5088(int nid); /* digest by number */
extern void *func_006E50B0(int nid); /* cipher by number */

/* Finds a fingerprint method (such as MD5 or SHA-1) from a packed method name: turns the name into its number, then
   looks the fingerprint method up by number. Out: the method, or 0. Most likely SSL-C's EVP_OBJ_get_digestbyobj: File
   2's copy of the disc check names its identical twin (at 0x6D4810) so.
   Runs during the DNAS check.
   Games: File 1 only.
   Versions: Japanese; the USA release also has it. */
void *func_006E50D8(ASN1_OBJECT *obj) {
    return func_006E5088(func_006E8388(obj));
}

/* Finds a scrambling method from a packed method name: turns the name into its number, then looks the scrambling method
   up by number. Out: the method, or 0. Most likely SSL-C's EVP_OBJ_get_cipherbyobj: File 2's copy names its identical
   twin (at 0x6D4838) so.
   Runs during the DNAS check.
   Games: File 1 only.
   Versions: Japanese; the USA release also has it. */
void *func_006E5100(ASN1_OBJECT *obj) {
    return func_006E50B0(func_006E8388(obj));
}

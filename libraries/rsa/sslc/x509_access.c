// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > x509_access.c */
/* RSA's SSL-C as linked into NETHTTP.BIN: X509 accessors and lookup methods. Names from the game's symbol lists
   (MH1's symbols); the layouts below are only what these functions read.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

typedef struct {
    void *notBefore;            /* 0x0 */
    void *notAfter;             /* 0x4 */
} X509_VAL;

typedef struct {
    void *version;              /* 0x00 */
    void *serialNumber;         /* 0x04 */
    void *signature;            /* 0x08 */
    void *issuer;               /* 0x0C */
    X509_VAL *validity;         /* 0x10 */
    void *subject;              /* 0x14 */
} X509_CINF;

typedef struct {
    void *unk0;
    X509_CINF *cert_info;       /* 0x4 */
} X509;

typedef struct {
    int unk0;
    void *unk4;
    void *data;                 /* 0x8 */
} X509_NAME_DATA;

typedef struct {
    void *object;               /* 0x0 */
    void *unk4;
    X509_NAME_DATA *value;      /* 0x8 */
} X509_NAME_ENTRY;

extern char D_00719AE0[];

/* Gives the name of the authority that signed a certificate.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by X509_verify_cert,
   internal_verify, print_cert_info and ssl_verify_cb; SSLCERT_normal_setup passes it on to be called.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void *X509_get_issuer_name(X509 *x) {
    return x->cert_info->issuer;
}

/* Gives the name of a certificate's owner.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by X509_find_by_subject,
   X509_verify_cert, internal_verify and others; SSLCERT_normal_setup passes it on to be called.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void *X509_get_subject_name(X509 *x) {
    return x->cert_info->subject;
}

/* Gives a certificate's serial number.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by
   X509_get_serialNumber_buf and sslcert_get_serialNumber_info.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void *X509_get_serialNumber(X509 *x) {
    return x->cert_info->serialNumber;
}

/* Gives the date a certificate starts to be valid.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by X509_get_notBefore_buf,
   X509_get_notBefore_str, internal_verify and others.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void *X509_get_notBefore(X509 *x) {
    return x->cert_info->validity->notBefore;
}

/* Gives the date a certificate stops being valid.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by X509_get_notAfter_buf,
   X509_get_notAfter_str, internal_verify and others.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void *X509_get_notAfter(X509 *x) {
    return x->cert_info->validity->notAfter;
}

/* Gives the bytes of the text of one part of a certificate name.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link; called by print_name_info.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void *X509_NAME_ENTRY_get_data_ptr(X509_NAME_ENTRY *ne) {
    return ne->value->data;
}

/* Gives the table of functions that read and write a certificate as packed bytes (d2i_X509, i2d_X509 and the ones
   to make and free a certificate record; see libraries/README.md). The table is D_00719AE0.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). It came
   with the library for the game's secure (HTTPS) online link and the DNAS check (Sony's online disc check), but
   nothing in the game calls it.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void *X509_asn1_meth(void) {
    return D_00719AE0;
}

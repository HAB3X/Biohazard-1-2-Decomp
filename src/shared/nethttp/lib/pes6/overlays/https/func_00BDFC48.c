// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDFC48.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BA0018 X509_NAME_ENTRY_new
#define func_00BA0090 X509_NAME_ENTRY_free
#define func_00BDFC48 X509_NAME_ENTRY_create_by_OBJ
#define func_00BDFD38 X509_NAME_ENTRY_set_object
#define func_00BDFDA8 X509_NAME_ENTRY_set_data

#include "pes6/https/ssleay_091b_types.h"

typedef struct X509_name_entry_st {
    ASN1_OBJECT *object;
    ASN1_STRING *value;
    int set;
    int size;
} X509_NAME_ENTRY;
extern X509_NAME_ENTRY *func_00BA0018(void);
extern void func_00BA0090(X509_NAME_ENTRY *a);
extern int func_00BDFD38(X509_NAME_ENTRY *ne, ASN1_OBJECT *obj);
extern int func_00BDFDA8(X509_NAME_ENTRY *ne, int type, unsigned char *bytes, int len);


// src: PES6 src/overlays/https/func_00BDFC48.c func_00BDFC48
X509_NAME_ENTRY *func_00BDFC48(X509_NAME_ENTRY **ne, ASN1_OBJECT *obj, int type,
                               unsigned char *bytes, int len) {
    X509_NAME_ENTRY *ret;
    if ((ne == 0) || ((*ne) == 0)) {
        if ((ret = func_00BA0018()) == 0)
            return (void *)0;
    } else
        ret = *ne;
    if (!func_00BDFD38(ret, obj))
        goto err;
    if (!func_00BDFDA8(ret, type, bytes, len))
        goto err;
    if ((ne != 0) && ((*ne) == 0))
        *ne = ret;
    return ret;
err:
    if ((ne == 0) || (ret != (*ne)))
        func_00BA0090(ret);

    return (void *)0;
}

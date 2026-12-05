// cc: ee-gcc2.9-991111 -O2 -G0
/* netdnas: library code inside the DNAS overlay (not the DNAS check itself). */
#define func_00BE3260 func_00712138
#include "pes6/https/x509_store_object.h"

// src: PES6 src/overlays/https/func_00BDD620.c func_00BDD620
void func_0070CD50(X509_OBJECT *object) {
    if (object->type == 1)
        func_00BE3260(object->data.x509);
}

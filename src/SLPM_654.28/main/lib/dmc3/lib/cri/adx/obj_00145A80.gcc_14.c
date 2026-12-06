// cc: ee-gcc2.96 -O2 -G0
/* From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_00145A80.gcc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00145DA8 read_libmc2_cluster_from_bulk_cache_or_scaled_backend
#define func_00145E38 delegate_libmc2_single_cluster_read_through_bulk_cache
void func_00145DA8();


// src: DMC3 src/lib/cri/adx/obj_00145A80.gcc.c func_00145E38
void func_00145E38() {
    func_00145DA8();
}

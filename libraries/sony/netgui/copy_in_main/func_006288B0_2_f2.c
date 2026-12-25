// cc: mwcps2-3.0b52-030722 -O3 -str readonly
/* FILE 2 ONLY | libraries > sony > netgui > copy in main > func_006288B0_2_f2.c */
/* Scene data: freeing the models and motions.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission):
   src/overlays/memorycard/func_006288B0.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

void TexCache_FreeAll(void);
void release_cached_models(void);
void release_all_motion_resources(void);
void release_all_motion_cache_tokens(void);

/* Frees the loaded pictures, the models and the stored animation data, by calling each part's own clean-up in turn.
   Games: File 2 only.
   Versions: Japanese. */
// src: PES6 src/overlays/memorycard/func_006288B0.c func_006288B0
void release_models_and_motion_caches(void) {
    TexCache_FreeAll();
    release_cached_models();
    release_all_motion_resources();
    release_all_motion_cache_tokens();
}

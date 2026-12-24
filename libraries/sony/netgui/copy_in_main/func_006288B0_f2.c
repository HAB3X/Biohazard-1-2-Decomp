// cc: mwcps2-3.0b52-030722 -O3 -str readonly
/* FILE 2 ONLY | libraries > sony > netgui > copy in main > func_006288B0_f2.c */
/* Motion data: freeing all of it.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission):
   src/overlays/memorycard/func_006288B0.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

void CharMotions_ReleaseAll(void);
void release_extra_motion_stores(void);
void release_motion_store_pairs(void);
void release_scene_motion_resources(void);

/* Frees all stored animation data: the characters' own, the extra sets, the paired sets and the cutscenes'.
   Games: File 2 only.
   Versions: Japanese. */
// src: PES6 src/overlays/memorycard/func_006288B0.c func_006288B0
void release_all_motion_resources(void) {
    CharMotions_ReleaseAll();
    release_extra_motion_stores();
    release_motion_store_pairs();
    release_scene_motion_resources();
}

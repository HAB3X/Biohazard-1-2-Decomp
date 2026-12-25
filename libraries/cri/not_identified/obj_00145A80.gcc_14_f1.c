// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > not identified > obj_00145A80.gcc_14_f1.c */
/* Memory card library (libmc2): reading a cluster.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_00145A80.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

int read_libmc2_cluster_from_bulk_cache_or_scaled_backend(int dev, void *dst, int cluster);

/* Reads one cluster (a fixed-size piece) of a memory card, through the card library's store of recently used
   clusters. In: `dev`, the card's connection; `dst`, where to put the bytes; `cluster`, which one; `count` is not
   handed on. Out: the answer of the read.
   Games: File 1 only.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/adx/obj_00145A80.gcc.c func_00145E38 (the same bytes as this function, under the donor's name)
int delegate_libmc2_single_cluster_read_through_bulk_cache(int dev, void *dst, int cluster, int count) {
    return read_libmc2_cluster_from_bulk_cache_or_scaled_backend(dev, dst, cluster);
}

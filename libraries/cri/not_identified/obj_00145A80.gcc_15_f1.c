// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > not identified > obj_00145A80.gcc_15_f1.c */
/* Memory card library (libmc2): writing a cluster.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_00145A80.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

int _sceMcpWriteUserClustOnCache(int dev, void *src, int cluster);

/* Passes its value straight on to _sceMcpWriteUserClustOnCache and returns the answer: in this copy, a square root.
   Games: File 1 only.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/adx/obj_00145A80.gcc.c func_00145E38 (the same bytes as this function, under the donor's name)
int delegate_libmc2_buffered_single_cluster_write(int dev, void *src, int cluster, int count) {
    return _sceMcpWriteUserClustOnCache(dev, src, cluster);
}

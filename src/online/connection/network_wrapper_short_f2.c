/* FILE 2 ONLY | online > connection > network_wrapper_short_f2.c */
/* SUBMAIN.BIN, File 2: one short function. Its place in the network wrapper comes from its address only: it waits
   for the DMA and clears video memory lists, and nothing in the code ties it to the network.
   Games: File 2 only.
   Versions: Japanese. */

#include "network_wrapper_short_f2_decls.h"

/* flush_dma_and_frames: dma stands for DMA copy.
   flush_dma_and_frames: lets the graphics hardware finish and then forgets every picture in video memory. It waits for
   the drawing commands already on their way to the graphics chip (DMA: a copy the hardware does by itself), runs one
   frame of the system's background work (Frame_RunSystemFrames), and empties the list of pictures loaded in video
   memory, so the next screen starts clean. Runs in File 2's scenario-choice step of the title menus
   (run_scenario_stepF2) as it fades out, and as the COLLECTION's character and partner lists set up their wheels.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void flush_dma_and_frames(void) {
    flPS2DmaWait();
    Frame_RunSystemFrames(1);
    flPS2DeleteAllVramList();
}

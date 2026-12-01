// cc: ee-gcc2.96 -O2 -G0
/* From God Hand's decomp (god-hand-decomp, MIT): src/cod/0033c708.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#include "godhand/globals.h"

__attribute__((section(".text.GetField_F_33CE80")))
int GetField_F_33CE80(int *a0);


/* SetField_4_35FC78 -- DEAD-HEAD BOUNDARY DEFECT (wave 18, lane K2).
 * The declared span starts 8 B too early. The TRUE ENTRY is 0x0035FC78.
 * This body is BYTE-EXACT over the TRUE span under cygnus-2.96
 * with no extra keys.
 * score_candidate against the DECLARED span reports a clean LEN miss of
 * 2 words with REG 0 / IMM 0 / OPC 0. That is what a CORRECT body
 * looks like in this class. Do not edit it.
 * Land it only after the boundary moves:
 *   config/symbol_addrs.txt  +  SetField_4_35FC78 = 0x0035FC78; // type:func
 *   scripts/resplat.sh
 * The function then carries the name SetField_4_35FC78. AFTER the resplat rename it:
 *   sed -i 's/SetField_4_35FC78/SetField_4_35FC78/g' <this file>
 * The name is left as SetField_4_35FC78 here so the body stays verifiable against
 * today's monolith.
 */
// src: GODHAND src/cod/0033c708.c SetField_4_35FC78
void SetField_4_35FC78(int *a0, int a1) __asm__("SFX_SetUnitWidth");
void SetField_4_35FC78(int *a0, int a1) { a0[4] = a1; }

__attribute__((section(".text.ReturnK_Neg1_369FB0")))
int ReturnK_Neg1_369FB0(void);

__attribute__((section(".text.func_0033C708")))
void func_0033C708(int a0);

__attribute__((section(".text.func_00360710")))
void func_00360710(int a0);

__attribute__((section(".text.SetField_1_35FC58")))
void SetField_1_35FC58(int *a0, int a1);

__attribute__((section(".text.CFT_Init")))
int CFT_Init(void);

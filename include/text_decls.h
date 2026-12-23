/* BOTH GAMES | include > text_decls.h */
#ifndef TEXT_DECLS_H
#define TEXT_DECLS_H

#include "common.h"
#include "options.h"

extern u8 *gMessageTable[];
extern char gMessageText[];
extern char *D_00217870[]; /* menu labels */
extern char *D_002177F0[];
extern char *D_00217830[];
extern char **D_00217900[]; /* description lines of each save file */
extern char **D_0023A078[2];
extern u8 *D_00306650[]; /* (Options) the event list (evelist.dat) */
extern char D_00308F30[]; /* converted text */
extern char *D_002180F0[90]; /* the extra characters' names */
extern char *D_002176F0[];
#ifdef VERSION_F2
extern char **D_0021ECC0[]; /* per language: the extra characters' names */
extern char **D_0021EBE0[]; /* per language: menu labels */
extern char **D_0021EB60[]; /* per language: the two strings */
#endif
#ifndef VERSION_F2
extern char *D_00239FF8[2];
#endif
#ifdef VERSION_F2
extern char **D_0021EBA0[]; /* per language: the characters' default names */
extern char ***D_0021ED00[]; /* per language: the results screen's heading groups */
extern char **D_0021EAE0[]; /* per language */
extern char **D_0021EB20[];
extern char **D_0021EBC0[];
#endif
#ifndef VERSION_F2
extern char *D_00217780[];
extern char *D_00217850[];
#endif
#ifdef VERSION_F2
extern char **D_0021EB40[]; /* per language: the inventory menu's labels */
/* File 2's per-language string tables, one getter each: entry n of the current language's table. */
extern char **D_0021EB00[];
extern char **D_0021EB80[];
extern char ***D_0021EC00[];
extern char **D_0021ED20[];
extern char **D_0021F020[];
extern char **D_0021F040[];
extern char **f2_D_0021F080[];
extern char **D_0021ECE0[];
#endif
#ifdef VERSION_F2
extern char *D_00249550;
#endif

#endif

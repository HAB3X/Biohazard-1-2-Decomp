// cc: mwcps2-3.0.3-020716 -O4,p -sdatathreshold 0 -char signed
/* BOTH GAMES | libraries > unidentified > scriptBase_4.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/Libs/SFOLib/Source/scriptBase_4.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

/* How this file is put together. It joins several of the original program's source files ("pieces"), each between
   two lines, "pragma push" and "pragma pop", which save and restore the compiler's settings. A "declaration" is a line that
   tells the compiler (the program that turns this text into the game's machine code) that a name exists, such as a
   function, a stored value or a kind of record, without making any code. The compiler writes some of a piece's code
   out late, when it meets the next function; so each piece ends with an empty marker function, which makes the
   compiler write that code there, while the piece's own settings and declarations still apply. The markers make no
   code in the game. Their names come from the donor's file-joining tool (Syphon Filter's merge_units.py):
   "merge_flush_" plus the piece's label, func_ and the place of one of the piece's functions in Syphon Filter's
   program (func_003D7590 is cScriptBase_getClass there). */
#pragma push /* merge_units */
#include "libgcc/types_7.h"

extern char D_00554F28[];

int cScriptBase_getClass(int a0);

/* An empty marker at the end of one joined piece (see the top of the file); it makes no code in the game.
   Name: from the donor's file-joining tool (see the top of the file).
   Games: Both games.
   Versions: Japanese. */
static inline void merge_flush_func_003D7590(void) {}
#pragma pop /* merge_units */

#pragma push /* merge_units */

#include "other/scriptBase_types.h"

extern PtrVec* D_00554F30;

int cScriptBase_getEnum(int id);

/* An empty marker at the end of one joined piece (see the top of the file); it makes no code in the game.
   Name: from the donor's file-joining tool (see the top of the file).
   Games: Both games.
   Versions: Japanese. */
static inline void merge_flush_func_003D75C0(void) {}
#pragma pop /* merge_units */

#pragma push /* merge_units */
#pragma cplusplus on
#include "other/alloc_guard.h"
extern "C" {
extern char D_004BD3B0[];
void* cMemMan_Allocate(int pool, int size, char* file, int line);
int strlen(const char* s);
void* memcpy(void* d, const void* s, int n);
}
void* SD_Alloc(int n);
extern "C" char* cScriptBase_myStrdup(char* s);

/* An empty marker at the end of one joined piece (see the top of the file); it makes no code in the game.
   Name: from the donor's file-joining tool (see the top of the file).
   Games: Both games.
   Versions: Japanese. */
static inline void merge_flush_func_003D75E0(void) {}
#pragma pop /* merge_units */

#pragma push /* merge_units */
#pragma cplusplus on
#pragma inline_depth(10)
extern "C" {
void std_vector_pod_int_resize(void* v, int n, int* val);
}
typedef struct { int pad0; int count; int* data; } V76D0;
typedef struct { int pad0; int x4; V76D0 vec; char pad14[0x38 - 0x14]; int x38; } O76D0;
extern "C" {
O76D0* FuncDef_ctor_charP_intPintPint_bool(void* p, char* name, int a, signed char f);
#if 0  
void std_vector_FuncDefPtr_push_back(int list, O76D0** o);
#endif  
int std_vector_FuncDefPtr_push_back(PtrVec* v, int value);  
#define std_vector_FuncDefPtr_push_back(a0, a1) ((void)std_vector_FuncDefPtr_push_back((PtrVec *)(a0), (int)(a1)))  

extern int D_00554F20;
}
int* At(V76D0* v, unsigned int i);

/* Gets memory from the script library's memory manager, noting the source line that asked (the manager keeps the
   source file's name, stored in the game's data, and the line with each block, so memory never given back can be
   traced to the code that asked for it). The script library (cScriptBase) is
   the game's store of named functions, classes and lists that scripts can call. The original code had this helper
   written out inside its callers; writing it as a helper gives the same bytes. AllocGuard (include/other/
   alloc_guard.h) holds the memory manager's lock while it works.
   Name: worked out from what it does (the original wrote it inside its callers).
   Nothing in the C code calls it: the script library's functions that use it are still machine code (asm).
   Games: Both games.
   Versions: Japanese. */
static inline void* ScriptAlloc(int n, int line) {
    AllocGuard g;
    return cMemMan_Allocate(0, n, D_004BD3B0, line);
}
extern "C" void cScriptBase_addGameFunc(char* name, int a, int x4, int n, int* src, signed char f);
#undef std_vector_FuncDefPtr_push_back /* merge_units */
/* An empty marker at the end of one joined piece (see the top of the file); it makes no code in the game.
   Name: from the donor's file-joining tool (see the top of the file).
   Games: Both games.
   Versions: Japanese. */
static inline void merge_flush_func_003D76D0(void) {}
#pragma pop /* merge_units */

#pragma push /* merge_units */

extern int std_vector_pod_int_insert(PtrVec* v, int* pos, int n, int value);

int std_vector_FuncDefPtr_push_back(PtrVec* v, int value);

/* An empty marker at the end of one joined piece (see the top of the file); it makes no code in the game.
   Name: from the donor's file-joining tool (see the top of the file).
   Games: Both games.
   Versions: Japanese. */
static inline void merge_flush_func_003D7910(void) {}
#pragma pop /* merge_units */

#pragma push /* merge_units */


/* Does nothing: the script library's developers' print (the game's scripts' messages for its makers), emptied in the
   released game. It takes any number of values
   and ignores them.
   Called by Effect_FreePart, Char_LoadFaceMotion, record_pool_reserve, combine_sound_payloads.
   Name: from Syphon Filter's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/Libs/SFOLib/Source/scriptBase_4.c cScriptBase_sm_printf
void cScriptBase_sm_printf(int fmt, ...) {
}

/* An empty marker at the end of one joined piece (see the top of the file); it makes no code in the game.
   Name: from the donor's file-joining tool (see the top of the file).
   Games: Both games.
   Versions: Japanese. */
static inline void merge_flush_func_003D7930(void) {}
#pragma pop /* merge_units */

#pragma push /* merge_units */
#pragma cplusplus on
#pragma inline_depth(10)

typedef struct { int pad0; int count; void** data; } Pool_3D7960;
typedef struct { void* buf; char m4[0x10]; void* p14; } A_3D7960;
typedef struct { void* buf; char pad4[0x10]; void* p14; } C_3D7960;
extern struct TimerPause;
extern "C" {
extern Pool_3D7960* volatile D_00554F18;
#if 0 /* merge_units */
extern Pool_3D7960* volatile D_00554F20;
#endif /* merge_units */
#define D_00554F20 (*(Pool_3D7960 * volatile*)&D_00554F20) /* merge_units */

#if 0 /* merge_units */
extern Pool_3D7960* volatile D_00554F28;
#endif /* merge_units */
#define D_00554F28 (*(Pool_3D7960 * volatile*)&D_00554F28) /* merge_units */

#if 0 /* merge_units */
extern Pool_3D7960* volatile D_00554F30;
#endif /* merge_units */
#define D_00554F30 (*(Pool_3D7960 * volatile*)&D_00554F30) /* merge_units */

extern int D_00554F38;
extern int D_00554F40;
extern int D_00554F48;
extern int D_00554F50;
void cMemMan_Deallocate(int pool, void* p, char* file, int line);
void cTimerDisable_dtor(TimerPause* g, int f);
void cTimerDisable_ctor(TimerPause* g);
void FuncDef_dtor(void* p, int f);
void ClassDef_dtor(void* p, int f);
void std_vector_deleter_EnumField_dtor(void* p, int f);
}
/* While one of these lives, the game's timer is paused (cTimerDisable): its maker starts the pause and its ending
   stops it. */
struct TimerPause { char c; TimerPause() { cTimerDisable_ctor(this); } __declspec(weak) __declspec(ALLOC_GUARD_DTOR) ~TimerPause() { cTimerDisable_dtor(this, -1); } };

/* Destroys an enum's list of fields (an "enum" is a named list of numbers a script can use), if there is one. The
   game's code checks "is there one?" three times over, as three nested helpers did in the original code; this one
   and the two below copy that, so the bytes come out the same.
   Name: worked out from what it does. Only DeleteEnumList2 calls it.
   Games: Both games.
   Versions: Japanese. */
static inline void DeleteEnumList3(void* p) { if (p) std_vector_deleter_EnumField_dtor(p, 0); }

/* The second of the three checks: hands the list on to DeleteEnumList3 if there is one.
   Name: worked out from what it does. Only DeleteEnumList calls it.
   Games: Both games.
   Versions: Japanese. */
static inline void DeleteEnumList2(void* p) { if (p) DeleteEnumList3(p); }

/* The first of the three checks: hands the list on to DeleteEnumList2 if there is one.
   Name: worked out from what it does. Only ClearEnumDef calls it.
   Games: Both games.
   Versions: Japanese. */
static inline void DeleteEnumList(void* p) { if (p) DeleteEnumList2(p); }

/* Gives a block of memory back to the script library's memory manager, noting the source line (the source file's
   name and `line`, so the manager can trace memory never given back), with the manager's lock held (AllocGuard).
   Name: worked out from what it does. ClearEnumDef and ClearTwoBlockDef call it.
   Games: Both games.
   Versions: Japanese. */
static inline void FreeScriptMemory(void* p, int line) { AllocGuard g; cMemMan_Deallocate(0, p, D_004BD3B0, line); }

/* Cleans up an enum definition (a named list of numbers for scripts): frees its text and destroys its list of fields.
   0x1D8 (line 472 of the original source) is the line the memory manager is told.
   Name: worked out from what it does. Only DeleteEnumDef calls it.
   Games: Both games.
   Versions: Japanese. */
static inline void ClearEnumDef(A_3D7960* a) { FreeScriptMemory(a->buf, 0x1D8); DeleteEnumList(a->m4); }

/* Cleans up a script definition record that holds two blocks of memory: frees its first block and, if it has one,
   its second. (The code shows only the two blocks; which of the script library's kinds of definition this is, is not
   known yet.) 0x1F9 and 0x1FC (lines 505 and 508 of the original source) are the lines the memory manager is told.
   Name: worked out from what it does. Only DeleteTwoBlockDef calls it.
   Games: Both games.
   Versions: Japanese. */
static inline void ClearTwoBlockDef(C_3D7960* c) { FreeScriptMemory(c->buf, 0x1F9); if (c->p14) FreeScriptMemory(c->p14, 0x1FC); }

/* Cleans up an enum definition (ClearEnumDef) and frees the record itself (line 0xF2, 242).
   Name: worked out from what it does. Nothing in the C code calls it: the script library's functions that use it are
   still machine code (asm).
   Games: Both games.
   Versions: Japanese. */
static inline void DeleteEnumDef(A_3D7960* a) { AllocGuard g; if (a) ClearEnumDef(a); cMemMan_Deallocate(0, a, D_004BD3B0, 0xF2); }

/* Cleans up a two-block definition (ClearTwoBlockDef) and frees the record itself (line 0xFE, 254).
   Name: worked out from what it does. Nothing in the C code calls it: the script library's functions that use it are
   still machine code (asm).
   Games: Both games.
   Versions: Japanese. */
static inline void DeleteTwoBlockDef(C_3D7960* c) { AllocGuard g; if (c) ClearTwoBlockDef(c); cMemMan_Deallocate(0, c, D_004BD3B0, 0xFE); }

/* Destroys and frees a script function definition (a game function scripts may call), with the game's timer paused
   meanwhile (TimerPause: cTimerDisable while it lives). Line 0xF8 (248).
   Name: worked out from what it does. Only DeleteFuncDef3 calls it.
   Games: Both games.
   Versions: Japanese. */
static inline void DeleteFuncDefNow(void* b) { TimerPause g; FuncDef_dtor(b, -1); cMemMan_Deallocate(0, b, D_004BD3B0, 0xF8); }

/* Destroys and frees a script class definition (a kind of game object scripts may use), with the timer paused
   (TimerPause). Line 0x104 (260).
   Name: worked out from what it does. Only DeleteClassDef3 calls it.
   Games: Both games.
   Versions: Japanese. */
static inline void DeleteClassDefNow(void* d) { TimerPause g; ClassDef_dtor(d, -1); cMemMan_Deallocate(0, d, D_004BD3B0, 0x104); }

/* Hands a function definition on to DeleteFuncDefNow. This one and the two below are three plain hand-ons, as three
   nested helpers were in the original code; copying them gives the same bytes.
   Name: worked out from what it does. Only DeleteFuncDef2 calls it.
   Games: Both games.
   Versions: Japanese. */
static inline void DeleteFuncDef3(void* b) { DeleteFuncDefNow(b); }

/* Hands a function definition on to DeleteFuncDef3 (the second hand-on).
   Name: worked out from what it does. Only DeleteFuncDef calls it.
   Games: Both games.
   Versions: Japanese. */
static inline void DeleteFuncDef2(void* b) { DeleteFuncDef3(b); }

/* Hands a function definition on to DeleteFuncDef2 (the first hand-on).
   Name: worked out from what it does. Nothing in the C code calls it: the script library's functions that use it are
   still machine code (asm).
   Games: Both games.
   Versions: Japanese. */
static inline void DeleteFuncDef(void* b) { DeleteFuncDef2(b); }

/* Hands a class definition on to DeleteClassDefNow: three plain hand-ons as for DeleteFuncDef, for the same
   reason.
   Name: worked out from what it does. Only DeleteClassDef2 calls it.
   Games: Both games.
   Versions: Japanese. */
static inline void DeleteClassDef3(void* d) { DeleteClassDefNow(d); }

/* Hands a class definition on to DeleteClassDef3 (the second hand-on).
   Name: worked out from what it does. Only DeleteClassDef calls it.
   Games: Both games.
   Versions: Japanese. */
static inline void DeleteClassDef2(void* d) { DeleteClassDef3(d); }

/* Hands a class definition on to DeleteClassDef2 (the first hand-on).
   Name: worked out from what it does. Nothing in the C code calls it: the script library's functions that use it are
   still machine code (asm).
   Games: Both games.
   Versions: Japanese. */
static inline void DeleteClassDef(void* d) { DeleteClassDef2(d); }
extern "C" void cScriptBase_FreeScriptSyms(void);
#undef D_00554F20 /* merge_units */
#undef D_00554F28 /* merge_units */
#undef D_00554F30 /* merge_units */
/* An empty marker at the end of one joined piece (see the top of the file); it makes no code in the game.
   Name: from the donor's file-joining tool (see the top of the file).
   Games: Both games.
   Versions: Japanese. */
static inline void merge_flush_func_003D7960(void) {}
#pragma pop /* merge_units */

#pragma push /* merge_units */
typedef struct Node4 {
    int unk0;
    int next;
} Node4;

#if 0 /* merge_units */
extern Node4* D_00554F18;
#endif /* merge_units */
#define D_00554F18 (*(Node4 **)&D_00554F18) /* merge_units */

#if 0 /* merge_units */
extern Node4* D_00554F20;
#endif /* merge_units */
#define D_00554F20 (*(Node4 **)&D_00554F20) /* merge_units */

#if 0 /* merge_units */
extern Node4* D_00554F28;
#endif /* merge_units */
#define D_00554F28 (*(Node4 **)&D_00554F28) /* merge_units */

#if 0 /* merge_units */
extern Node4* D_00554F30;
#endif /* merge_units */
#define D_00554F30 (*(Node4 **)&D_00554F30) /* merge_units */

void cScriptBase_SetGameSymsAdded(void);
#undef D_00554F18 /* merge_units */
#undef D_00554F20 /* merge_units */
#undef D_00554F28 /* merge_units */
#undef D_00554F30 /* merge_units */
/* An empty marker at the end of one joined piece (see the top of the file); it makes no code in the game.
   Name: from the donor's file-joining tool (see the top of the file).
   Games: Both games.
   Versions: Japanese. */
static inline void merge_flush_func_003D7E30(void) {}
#pragma pop /* merge_units */

#pragma push /* merge_units */
#pragma push
#pragma cplusplus on
#pragma pop
#pragma push
#pragma cplusplus on
#include "other/buf_holder_dtor.h"
#pragma pop

#pragma cplusplus on
#define F_(b, o, T) (*(T*)((char*)(b) + (o)))
#define NULL 0
#pragma mpwc_relax on

extern "C" {
#if 0  
char * cMemMan_Allocate(int, int, char *, int);
#endif  
#define cMemMan_Allocate(a0, a1, a2, a3) ((char *)cMemMan_Allocate((a0), (a1), (a2), (a3)))  
                      
int cArrayCapacity_Int(int *);                           
#if 0  
int std_vector_VarDefPtr_reserve(char * , int);
#endif  
int std_vector_VarDefPtr_reserve(int a0, int a1);  
#define std_vector_VarDefPtr_reserve(a0, a1) (std_vector_VarDefPtr_reserve((int)(a0), (a1)))  
                       
#if 0  
int std_vector_VarDefPtr_ctor(char * );
#endif  
Rel* std_vector_VarDefPtr_ctor(Rel* r);  
#define std_vector_VarDefPtr_ctor(a0) ((int)std_vector_VarDefPtr_ctor((Rel *)(a0)))  
                            
#if 0  
int std_vector_FuncDefPtr_reserve(char * , int);
#endif  
int std_vector_FuncDefPtr_reserve(int a0, int a1);  
#define std_vector_FuncDefPtr_reserve(a0, a1) (std_vector_FuncDefPtr_reserve((int)(a0), (a1)))  
                       
#if 0  
int std_vector_FuncDefPtr_ctor(char * );
#endif  
Rel* std_vector_FuncDefPtr_ctor(Rel* r);  
#define std_vector_FuncDefPtr_ctor(a0) ((int)std_vector_FuncDefPtr_ctor((Rel *)(a0)))  
                            
#if 0  
int std_vector_EnumDefPtr_reserve(char * , int);
#endif  
int std_vector_EnumDefPtr_reserve(int a0, int a1);  
#define std_vector_EnumDefPtr_reserve(a0, a1) (std_vector_EnumDefPtr_reserve((int)(a0), (a1)))  
                       
#if 0  
int std_vector_EnumDefPtr_ctor(char * );
#endif  
Rel* std_vector_EnumDefPtr_ctor(Rel* r);  
#define std_vector_EnumDefPtr_ctor(a0) ((int)std_vector_EnumDefPtr_ctor((Rel *)(a0)))  
                            
#if 0  
int std_vector_ClassDefPtr_reserve(char * , int);
#endif  
int std_vector_ClassDefPtr_reserve(int a0, int a1);  
#define std_vector_ClassDefPtr_reserve(a0, a1) (std_vector_ClassDefPtr_reserve((int)(a0), (a1)))  
                       
#if 0  
int std_vector_ClassDefPtr_ctor(char * );
#endif  
Rel* std_vector_ClassDefPtr_ctor(Rel* r);  
#define std_vector_ClassDefPtr_ctor(a0) ((int)std_vector_ClassDefPtr_ctor((Rel *)(a0)))  
                            
#if 0  
extern char D_004BD3B0;
#endif  
#define D_004BD3B0 (*(char*)&D_004BD3B0)  


extern unsigned char g_ProfileLockEnabled;
extern unsigned char D_00554F10;
#if 0  
extern char * D_00554F18;
#endif  
#define D_00554F18 (*(char **)&D_00554F18)  


#if 0  
extern char * D_00554F20;
#endif  
#define D_00554F20 (*(char **)&D_00554F20)  


#if 0  
extern char * D_00554F28;
#endif  
#define D_00554F28 (*(char **)&D_00554F28)  


#if 0  
extern char * D_00554F30;
#endif  
#define D_00554F30 (*(char **)&D_00554F30)  


}
extern "C" void cScriptBase_checkInitTypes(void);

/* An empty marker at the end of one joined piece (see the top of the file); it makes no code in the game.
   Name: from the donor's file-joining tool (see the top of the file).
   Games: Both games.
   Versions: Japanese. */
static inline void merge_flush_func_003D7E90(void) {}
#undef cMemMan_Allocate /* merge_units */
#undef std_vector_VarDefPtr_reserve /* merge_units */
#undef std_vector_VarDefPtr_ctor /* merge_units */
#undef std_vector_FuncDefPtr_reserve /* merge_units */
#undef std_vector_FuncDefPtr_ctor /* merge_units */
#undef std_vector_EnumDefPtr_reserve /* merge_units */
#undef std_vector_EnumDefPtr_ctor /* merge_units */
#undef std_vector_ClassDefPtr_reserve /* merge_units */
#undef std_vector_ClassDefPtr_ctor /* merge_units */
#undef D_004BD3B0 /* merge_units */
#undef D_00554F18 /* merge_units */
#undef D_00554F20 /* merge_units */
#undef D_00554F28 /* merge_units */
#undef D_00554F30 /* merge_units */
#pragma pop /* merge_units */

#pragma push /* merge_units */
#pragma cplusplus on

/* An empty marker at the end of one joined piece (see the top of the file); it makes no code in the game.
   Name: from the donor's file-joining tool (see the top of the file).
   Games: Both games.
   Versions: Japanese. */
static inline void merge_flush_func_003D8160(void) {}
#pragma pop /* merge_units */

#pragma push /* merge_units */
#pragma cplusplus on

/* An empty marker at the end of one joined piece (see the top of the file); it makes no code in the game.
   Name: from the donor's file-joining tool (see the top of the file).
   Games: Both games.
   Versions: Japanese. */
static inline void merge_flush_func_003D8250(void) {}
#pragma pop /* merge_units */

#pragma push /* merge_units */
extern int std_vector_pod_int_reserve(int, int);

int std_vector_VarDefPtr_reserve(int a0, int a1);

Rel* std_vector_VarDefPtr_ctor(Rel* r);

int std_vector_FuncDefPtr_reserve(int a0, int a1);

Rel* std_vector_FuncDefPtr_ctor(Rel* r);

/* An empty marker at the end of one joined piece (see the top of the file); it makes no code in the game.
   Name: from the donor's file-joining tool (see the top of the file).
   Games: Both games.
   Versions: Japanese. */
static inline void merge_flush_func_003D8340(void) {}
#pragma pop /* merge_units */

#pragma push /* merge_units */
#pragma cplusplus on

/* An empty marker at the end of one joined piece (see the top of the file); it makes no code in the game.
   Name: from the donor's file-joining tool (see the top of the file).
   Games: Both games.
   Versions: Japanese. */
static inline void merge_flush_func_003D83A0(void) {}
#pragma pop /* merge_units */

#pragma push /* merge_units */
int std_vector_EnumDefPtr_reserve(int a0, int a1);

Rel* std_vector_EnumDefPtr_ctor(Rel* r);

int std_vector_ClassDefPtr_reserve(int a0, int a1);

Rel* std_vector_ClassDefPtr_ctor(Rel* r);

/* An empty marker at the end of one joined piece (see the top of the file); it makes no code in the game.
   Name: from the donor's file-joining tool (see the top of the file).
   Games: Both games.
   Versions: Japanese. */
static inline void merge_flush_func_003D8490(void) {}
#pragma pop /* merge_units */

#pragma push /* merge_units */
typedef char* va_list;
#define va_start(__AP, __LASTARG) (__AP = ((char*) __builtin_next_arg (__LASTARG) - (__builtin_args_info (2) >= 8 ? 0 : (8 - __builtin_args_info (2)) * 8)))
#define va_arg(__AP, __type) (*(__type *) (void *) ((__AP += 8) - 8))

extern int g_ProfileLockDepth;
typedef struct { char pad[8]; char** tab; } ScrMgr;
#if 0 /* merge_units */
extern ScrMgr* D_00554F28;
#endif /* merge_units */
#define D_00554F28 (*(ScrMgr **)&D_00554F28) /* merge_units */

void Alloc_Lock(int id);
void EnableIntc(int id);
#if 0 /* merge_units */
void* cMemMan_Allocate(int a, int size, char* file, int line);
#endif /* merge_units */
#define cMemMan_Allocate(a0, a1, a2, a3) (cMemMan_Allocate((a0), (a1), (a2), (a3))) /* merge_units */

void* MemberFunc_ctor(void* p, int a3, int a1, int a2, int count, int* args);
#if 0 /* merge_units */
void std_vector_MemberFuncPtr_push_back(char* list, void** item);
#endif /* merge_units */
int std_vector_MemberFuncPtr_push_back();

#if 0 /* merge_units */
void cScriptBase_addGameFunc(int a3, int a1, int a2, int count, int* args, int flag);
#endif /* merge_units */
#define cScriptBase_addGameFunc(a0, a1, a2, a3, a4, a5) (cScriptBase_addGameFunc((char *)(a0), (a1), (a2), (a3), (a4), (signed char)(a5))) /* merge_units */

int cScriptBase_registerFunc_int_intPintPint_intP_charP_etc(int id, int a1, int a2, int a3, int count, ...);
#undef D_00554F28 /* merge_units */
#undef cMemMan_Allocate /* merge_units */
#undef cScriptBase_addGameFunc /* merge_units */
/* An empty marker at the end of one joined piece (see the top of the file); it makes no code in the game.
   Name: from the donor's file-joining tool (see the top of the file).
   Games: Both games.
   Versions: Japanese. */
static inline void merge_flush_func_003D84F0(void) {}
#pragma pop /* merge_units */

#pragma push /* merge_units */

int std_vector_MemberFuncPtr_push_back(PtrVec* v, int value);

/* An empty marker at the end of one joined piece (see the top of the file); it makes no code in the game.
   Name: from the donor's file-joining tool (see the top of the file).
   Games: Both games.
   Versions: Japanese. */
static inline void merge_flush_func_003D8720(void) {}
#pragma pop /* merge_units */

#pragma push /* merge_units */
#pragma push
#pragma cplusplus on
#pragma pop

int sprintf(void *, const void *, ...);
extern void cScriptBase_checkInitTypes(void);
extern char* strrchr(const char*, int);
extern int buildNameWithPrefix(const char*);
#if 0 /* merge_units */
extern void cScriptBase_addGameFunc(char*, int, int, int, int*, int);
#endif /* merge_units */
#define cScriptBase_addGameFunc(a0, a1, a2, a3, a4, a5) (cScriptBase_addGameFunc((a0), (a1), (a2), (a3), (a4), (signed char)(a5))) /* merge_units */

extern char D_004BD3C8[];

int cScriptBase_registerFunc_intPintPint_intP_charP_int_etc(int a0, int a1, const char* name, int count, ...);

/* An empty marker at the end of one joined piece (see the top of the file); it makes no code in the game.
   Name: from the donor's file-joining tool (see the top of the file).
   Games: Both games.
   Versions: Japanese. */
static inline void merge_flush_func_003D8740(void) {}
#undef cScriptBase_addGameFunc /* merge_units */
#pragma pop /* merge_units */

#pragma push /* merge_units */
#pragma cplusplus on
extern struct Pt2_NEnt { char* name; int a; int b; };
extern struct Pt2_NType { int pad; char list[1]; };
extern struct Pt2_NReg { char pad[8]; Pt2_NType** types; };
extern "C" {
#if 0  
extern Pt2_NReg* D_00554F28;
#endif  
#define D_00554F28 (*(Pt2_NReg **)&D_00554F28)  


extern signed char D_00499C71[];
#if 0  
void* cMemMan_Allocate(int, int, char*, int);
#endif  
#define cMemMan_Allocate(a0, a1, a2, a3) (cMemMan_Allocate((a0), (a1), (a2), (a3)))  


void std_vector_FieldDefPtr_push_back(void*, Pt2_NEnt**);
}
extern "C" void cScriptBase_registerField(int type, char* name, int a, int b);

/* An empty marker at the end of one joined piece (see the top of the file); it makes no code in the game.
   Name: from the donor's file-joining tool (see the top of the file).
   Games: Both games.
   Versions: Japanese. */
static inline void merge_flush_func_003D88E0(void) {}
#undef D_00554F28 /* merge_units */
#undef cMemMan_Allocate /* merge_units */
#pragma pop /* merge_units */


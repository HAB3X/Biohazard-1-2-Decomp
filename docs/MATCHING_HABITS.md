# Matching habits

When a draft is close but does not match, the cause is usually one of a few dozen compiler habits. This page lists the
ones we have proved on Outbreak's code, grouped by what you see in `tools/try.py -v`. Find your symptom, try the
habits in order, and keep each try small. The last section says which odd forms may stay in finished code and which
send a function back to a draft.

Each habit says which compiler it was seen with:

- **MWCC**: Metrowerks CodeWarrior for PS2 3.0, which built the game code, the engine (`main`) and the online lobby
  and web pages. Most files use build 3.0b52 at `-O3`; some use 3.0b38 ([COMPILER.md](COMPILER.md)).
- **ee-gcc 2.9**: Sony's GCC 2.9, which built the Sony SDK and the HTTP library.
- **ee-gcc 2.96**: Sony's GCC 2.96, which built the CRI sound and movie libraries.

A habit marked for one compiler has not been tested on the others. [DECOMPILING.md](DECOMPILING.md) covers the steps
around this: setting up, drafting, `try.py`, naming and landing.

## Before you try forms

These four checks found more matches than any amount of rewriting. Do them first.

- **Look for C that exists already.** A finished copy of the function in the other game, or in another program of
  the same game, is the best draft: one park went from 9 words off to 0 in four tries that way. Overlays share code,
  so the copy may be in any program. Then look for a Monster Hunter or other Capcom donor (`tools/donors.py --function NAME`,
  `tools/port_twin.py`). Open a donor whose name is the same even when its score is low. *All compilers.*
- **Read the real difference, not the count.** `try.py` compares word by word, so one missing instruction makes every
  later word differ. Line the two sides of `try.py -v` up with a diff (Python's `difflib` will do) before you judge
  how far off a draft is. A draft "588 words off" was three missing instructions. *All compilers.*
- **Check every call against the original's argument registers.** A value sitting in `a1` or `a2` for no reason is
  often an argument the draft does not pass. Read the callee's first instructions: if it reads `a1` on entry, it
  takes a second argument. The opposite happens too: a draft passed a size to `sfd_InitSj`, which takes no argument
  at all, and `a0` simply held a constant. Two of six matches in one session came from a missing or extra argument.
  *All compilers.*
- **Compare instruction kinds before registers.** Hide the register names and compare what is left. If the kinds
  differ, no declaration order will help: look for a missing block, a wrong type or a wrong optimisation level.
  *All compilers.*

## Registers swapped, everything else the same

This is the most common near-miss. The habits below are for MWCC unless they say otherwise.

### Where a local is declared

- **Top-level locals: later-declared gets the lower register.** This holds only for locals declared at the top of the
  function. To find the order, read the original's registers from highest to lowest: that is the declaration order.

  ```c
  /* original: pat in s4, s in s3, m in s2, left in s1, len in s0 */
  u8 *pat; u8 *s; int m; int left; int len;
  ```

  Saved registers follow declaration order backwards with 3.0b52, so a search over declaration orders is cheap and
  often enough. *MWCC.*
- **A local declared inside a block takes part differently.** When two halves of a loop have their registers crossed
  and no top-level order gives that, declare the locals inside the loop block that uses them:
  `for (...) { s32 hours; s32 mins; s32 secs; ... }`. Try each local in each block that uses it (the case block, the
  loop, the function's top). Try this together with optimisation level 4. *MWCC.*
- **A narrow local that needs masking always takes the lowest register.** A `u16`, `u8` or `s16` local lives in a
  compiler temporary, whatever its place in the declarations. Make it an `int` and mask in the expression; it then
  obeys declaration order.

  ```c
  int c; u8 *dst; int i;
  c = (src[0] << 8 | src[1]) & 0xFFFF;
  ```

  *MWCC.*

### Locals and temporaries

- **A local assigned once is not a real local.** The compiler folds it back into the expression, and its own
  temporary takes over (lowest register, any declaration order). Assign the value twice to keep the local:

  ```c
  n = w->used; p = base; p += n * 0x98; n = w->nbufs;
  cmd = n0 >> 4; cmd = 0x4F000000 | (cmd & 0xFFFFFF);
  ```

  The reverse also matters: a last value the original keeps in a temporary is stored straight
  (`sque_w_idx[0] = (i + 1) % 32;`), not through the local. *MWCC.*
- **The first-declared scratch local takes the lowest register.** The others go downward from the top register in
  declaration order. So a spare real local often has to stand first. *MWCC.*
- **A value the compiler hoists by itself cannot be moved.** Give the hoisted address or masked value a real local
  (`pi = &out[i];`, `row = &table[id];`, `last = n - 1;`) and then search declaration orders. *MWCC.*
- **Assign a local inside a loop test.** A declared local gets its register before the compiler's temporaries do.

  ```c
  for (i = 2; (slot = i) < 16; i++)
  while ((id = table[i].id) != 999)
  ```

  *MWCC.*
- **Scratch registers (`t0` to `t9`, then `s0` up in a function with no calls).** Read the original's registers from
  highest to lowest: that is the locals in declaration order, then temporaries in the order the compiler made them.
  When a local sits where a temporary should be, change which of the two is a local. Treat this as a hint: it does
  not explain every saved-register order. *MWCC.*

### Loops and counters

- **One counter, or one counter per loop.** A register that holds one thing early and a loop counter later may be one
  variable in the source (`j = stage; ... for (j = 1; ...)`). A loop that seems to need its own counter may use `i`
  like the function's other loops. And the opposite: when two unrelated loops share a counter, giving each its own
  can move the saved registers. Try both. *MWCC.*
- **A dead parameter may be the late loop's counter.** If two saved registers are swapped through a whole function,
  look at which variable a late loop counts with: the counter may share a register with a parameter that is dead by
  then. *MWCC.*

### Pointers, indexes and casts

- **`const` changes register choice.** A `const` on a global pointer table or on a local pointer
  (`const BrowserState *state`) moved two parks from 29 to 9 and from 39 to 12 words. *MWCC.*
- **Pointer for the body, index for an inner loop's test.** `r = &PlazaInfo[i];` for the body but
  `j < PlazaInfo[i].count` in the inner test makes the count hoist in an early pass. Sign: one hoisted value sits next
  to the pointer local in the register order. *MWCC.*
- **Index the table again instead of keeping a pointer.** With `gNetAreaList[row].lo = lo; ... gNetAreaList[row].cur`
  and no pointer local, the compiler makes its own address registers, later than any local, so they sort below the
  locals' registers. *MWCC.*
- **Write an expression out instead of keeping it in a local.** The compiler shares the value anyway, but the stores
  then use different address registers. Sign: one store goes through `base + offset` and another through a pointer
  register to the same element.

  ```c
  if (max <= share + min[i]) { used += share + min[i] - max; min[i] = max; } else { min[i] += share; }
  ```

  *MWCC.*
- **A cast inside an index changes which side is worked out first.** `table[n - 2].member[(s8)table[n - 2].cur]`
  reads the cursor first and adds the member's offset last. A signed-byte view of the same member, with no cast,
  adds them in the other order. A function full of odd address names near one table is usually plain
  `table[n - k].member` code: a typed global array folds `[n - 2]` into the address for loads, but not for an address
  that is taken. *MWCC.*
- **A real pointer local for `&local.member`.** An address the original keeps in a saved register is often a pointer
  local; with those declared, saved registers follow declaration order. *MWCC.*
- **A second pointer to the same global** (`SystemSave *sv = &gSystemSave;` beside `save`) shares `save`'s register
  at level 4, but an address reached through it is worked out again. *MWCC.*
- **A value read into a local before other statements** (`world = o->flags & 0x800;` before a call's set-up) keeps
  the pointer it is read through alive there, and moves that pointer off an argument register. *MWCC.*

### Types and calls

- **A static callee defined earlier in the same file.** MWCC then knows which registers the callee leaves alone, and
  the caller relies on that. Signs in the original: a caller-saved register live across a `jal`, a call whose
  argument register is never set, or an argument set before the last store instead of in the `jal`'s delay slot. Test:
  take the calls out of the draft one at a time; the one whose removal flips the registers is the static one. If the
  callee sits just before the function in the game and nothing else calls it, move it into this file and make it
  `static`. A function may also sit before its static callees: then it sets the argument again after each call, and
  the callees stay below it. *MWCC.*
- **A narrow parameter: `const` and the exact width.** A `const u8` or `const u16` parameter is masked once on entry;
  a plain one is masked at each use. Where the games differ, use a per-game typedef. *MWCC.*
- **An inline's narrow parameter.** Take an `int` and narrow it inside, and pass the value straight from memory:

  ```c
  static inline int IsSjisLead(s32 c) { u8 b = c; ... }
  ch = *text;
  if (!IsSjisLead((s8)*text)) { if (ch == 0) ... }
  ```

  *MWCC.*
- **True and false that are enum constants.** When a library's `TRUE` and `FALSE` are enum members, `cond ? TRUE :
  FALSE` compiles to a branch, or `li` plus `movn`. With plain 1 and 0 it becomes `xor` and `sltiu`. *MWCC.*
- **A `u16` parameter changes how the caller loads its arguments.** Check whether the callee still matches with that
  type, and change its definition, not only the caller's view. *MWCC.*
- **A function that returns a value but does not end in a `return`** never uses `v0` as scratch. If the draft has
  `v1` where the original has `v0`, check the last line. *MWCC.*

## Instructions short, long, or in the wrong delay slot

- **N instructions short, nothing else different: a `return` where you wrote `break`.** In a void function a
  `return;` before the end makes the compiler stop filling the delay slot after a branch, keep a branch of its own
  for every empty case, and keep a dead copy of an instruction just before a branch target. Signs in the original:

  ```
  beqz x / nop / li v1,5 / b end / sb v1     ->  if (...) { y = 5; } with a return elsewhere
  b end / nop  repeated                       ->  empty cases written as  case 3: return;
  ```

  Try `default: return;`, then `return;` instead of `break;` in the cases that do nothing, then an early `return;`
  instead of an `else`. Six parked functions matched in an hour from this one habit. *MWCC.*
- **Only the first exit gets the copy.** When several branches go to the same `return N`, only the first by address
  gets `li v0,N` in its delay slot. A stray `nop` or filled slot near the end of a switch means a `break` and a
  `return N` are swapped somewhere earlier. *MWCC.*
- **Too long, full of `b end; nop; ld ra`: no early returns at all.** Nest the ifs instead. *MWCC.*
- **A repeated `li reg,N` before a store** is a switch whose `case N:` falls into `default:`. The compare's constant
  stays when its branch is dropped. *MWCC.*
- **Switch tests come out in the reverse of the source's case order.** An empty `case 0:` placed last gives the
  leading `beqz`. *MWCC.*
- **A block at the very end of the function, entered by a jump and jumping back:**
  - back to a loop's test: the loop's test is entered from two places. The set-up before the loop sits at the end of
    each half of an if/else, and the loop is `for (; i < n; i++)`.
  - back to straight code: a one-pass loop, `for (i = 0; i < 1; i++)`.

  *MWCC.*
- **`slti $at` and a branch at a loop's end** means the bound is written `i <= 11`, not `i < 12`. `x > 0xFFFF` and
  `x >= 0x10000` also fill the delay slot before them differently. *MWCC.*
- **`if (x)` and `!x`, not `x != 0` and `x == 0`, on a `u8` or `u16` just read.** The comparison makes the compiler
  mask the value again (one more `andi`), and later uses share that masked copy. `if (x)` and `!x` test the register
  as it is. One File 2 function was 258 words off on this alone. *MWCC.*
- **Constants stored to a `u8` or `u16` local are `daddiu`; to an `int`, `addiu`.** *MWCC.*
- **A chained clear of `u16` locals** (`a = b = c = 0;`) gives one `andi x, $zero, 0xFFFF` and copies. *MWCC.*
- **A shared int-to-float conversion.** `(f32)size` in one use and plain `size` in the other stops the compiler
  sharing the conversion. A draft 10 instructions short came to the right length on that. *MWCC.*
- **A `beq` whose target differs in a right-length draft** is a wrong case body, not a register problem. *MWCC.*
- **A frame smaller than the draft's** can mean a smaller local buffer (96 bytes, not 128). *All compilers.*
- **m2c hides arguments past `a3`.** Read `t0` and `t1` before a `sprintf`-style call yourself. *All compilers.*
- **`do { } while (0)` counts as a loop.** The next label gets loop alignment (a `nop`), and register priorities count
  its uses twice. A `nop` that one side has and the other does not usually means "macro here or not". Use the form
  only where the library's real source has that macro. *ee-gcc 2.9.*
- **Where failure exits sit says how the ifs were written.** An exit moved behind the next one is the `else` of an
  if/else nest; exits at the very end were plain blocks in a loop. *ee-gcc 2.9.*

## Loads and stores in another order

- **Nearly always a wrong member type, not a flag.** ee-gcc may move a load ahead of an earlier store only when their
  types differ. An `int` member that is really an enum or a pointer changes the order. To test without touching
  headers, cast both sides in a scratch copy (`*(T *)&dst->m = *(T *)&src->m`) with a small enum `T` per member.
  Stack locals never conflict with loads through a pointer parameter; there the statement order decides.
  *ee-gcc 2.96.*
- **`char *`, `const char *` and `unsigned char *` are three different types**, stack locals included. *ee-gcc 2.9.*
- **A `volatile` member keeps its store in place.** Use it only where the data really is volatile. *ee-gcc.*
- **Stores to globals in an order no source explains.** The compiler is ordering them. Sweep the statement orders
  (720 runs of `try.py` take about five minutes) instead of forcing addresses. *MWCC.*
- **Two loads swapped in `+=`: a wrong signedness.** `u32 += s32` loads the right side first; `u32 += u32` the left.
  `(u32)a + (u32)b` and `(u32)a + b` pick different registers for the two loads. *MWCC.*
- **The original writes array elements directly but the draft keeps their addresses in registers.** The original
  used two views of the same memory. The compiler does not share addresses between an access through a struct's
  members and an access through an array or pointer cast of the same object. Write the first stores through one view
  and the later reads through the other, and try all 8 combinations of views for first stores, reads and last stores:

  ```c
  Vec3 d; d.x = ...;  ...  ((f32 *)&d)[0] += ...;
  ```

  *MWCC.*
- **A cast copy keeps two pointers apart.** A same-type copy of a pointer is folded away; a copy through another
  pointer type is kept. That often replaces `#pragma opt_propagation off`. *MWCC.*

- **Which side of `a & b` is worked out first follows the conversions.** A side with a conversion in it goes
  first: an int mask `1 << n` met with a `u32` word is converted, so the mask is worked out before the table's
  address. When the original forms the address first (srl, sll, addu, then andi, sllv, then the load), the table is
  plain `int`. Check a table's signedness against the mask before trying statement orders
  (RoomEnemies_CollectKinds: D_006D6150 as `s32[]`). *MWCC.*
- **A `u16` local compared with a byte is converted, and the loop pass lifts that conversion out as a temporary of
  its own**; an `int` local is compared as it is and keeps its declared place among the registers. *MWCC.*

## Float registers

- **An `extern f32 D_...` read through `gp` is often a plain literal.** The linker merges equal float literals from
  every program into main's small-data pool, so the same address turns up in unrelated files and looks like a shared
  variable. As an `extern` the compiler loads it early into its own register; as a literal (`0.4f`) it loads last.
  To check, read the four bytes at the address: a round value used by unrelated files is a literal. *MWCC.*
- **A float argument for an int parameter tells the parameter's width.** The conversion is hoisted out of a loop only
  for a 32-bit parameter. So which constant the original converts outside a loop tells you the prototype. Explicit
  casts do not give the same code. *MWCC.*
- **Two independent float assignments in one branch come out in the other order than written.** Swap the
  statements. *MWCC.*
- **A float local changes operand order.** `len = strlen(name); x += len / 2.0f * width;` with `len` an `f32` gave
  the original's multiply. *MWCC.*

## A value worked out again, or kept too long

- **The original works a value out once and keeps it across branches or calls; the draft repeats it.** The function
  was built at optimisation level 4:

  ```c
  #pragma push
  #pragma optimization_level 4
  ... the function ...
  #pragma pop
  ```

  With `try.py`, pass `--flags "-O4,s -str readonly"`. Signs: `n * 0x964` worked out once for a whole function,
  `addiu rX, sp, N` made once and used after calls. An 815-instruction function went from 760 instructions to the
  right length on this alone. Try it early on any near-miss; two of five engine matches needed it. Do not write an
  offset variable by hand instead. *MWCC.*
- **At level 4, two equal constants set in one block become a copy** (`daddu a1, a3, zero` for `j = 1` after
  `all = 1`). Put the two statements in the same block. *MWCC.*
- **Where a table pointer is assigned decides how it is used.** Assigned in the block that uses it, the compiler
  folds it to absolute addresses. One block further out, it keeps a register and lifts the assignment out of the
  loop. *MWCC.*
- **The original works an address out again although an earlier block already has it: the block names it twice.**
  The optimiser replaces an expression by the value an earlier block worked out (and keeps that in a saved register
  across calls), except when the same expression comes a second time later in the same block: then the first one in
  the block is worked out afresh. `start = &first[r]; ... for (k = *start; ...)` reuses the first loop's address;
  `start = &first[r]; ... for (k = first[r]; ...)`, with `*start` read inside the loop, works it out again. Matched
  load_door_skeleton_matrices in both games (22 words for two days). Print the optimiser's code as expressions to see
  it (`scratch/fb-main4/irpp.py` on a trace). *MWCC.*
- **Big offsets: scale the index in its own step and add it as a number.**

  ```c
  idx = focus; idx *= 4;
  item = *(BrowserObj **)((u32)work->pageObj + idx);   /* match: (work + offset) + index */
  out = (u8 *)((u32)buf + 0x100000);                   /* match: constant loaded early */
  ```

  `table[focus]` folds the offsets in another order. Two constants that are not folded (`+ 0x2BF000` then
  `+ 0x10000`) mean the second is added to a byte pointer. *MWCC.*
- **Indexing a table of pointers swaps the adds.** `((T **)base)[i]` adds the offset first; stepping it as bytes
  (`*(T **)&bytes[i * 4]`) adds the index first. *MWCC.*

## Addresses and data forms

- **A sized `extern` of 8 bytes or less is read through `gp`.** When the original uses an absolute address, declare an
  open array (`extern u8 name[];`). An open array's loads are also hoisted out of every loop; with a size, or as a
  struct member, they stay. Three globals read by absolute address were the whole of one "588 words off" draft.
  *MWCC.*
- **A global read again after each store, where only `volatile` seemed to give it.** Declare the object with its
  real size, over 8 bytes (or reach it as a member of its struct). With an open array, or a size of 8 bytes or less,
  the compiler keeps the first read across stores through pointers; with a known bigger size it reads again, as the
  original does. The size needs evidence: the pad words became `[4][12]` from the four pads' 0x30-byte records
  (run_title_frame, both games; Collection_ReadStick). Do not invent a size: ProgressBar_Draw and
  Room_StepMakeAndEnter match this way, but their words have separate globals beside them, so they stay drafts.
  *MWCC.*
- **An inline helper that returns a narrow type moves the narrowing.** `static inline s16 f()` sign-extends where it
  returns; returning `s32` and storing into the `s16` member narrows at the store, and the loads around it move with
  it (the brightness marker in step_brightness_screen and File 2's func_0055D0C0, 7 words each). *MWCC.*
- **A table read through a cast from another declared type** (`const`, bytes) keeps its pointer in a register; the
  same table with its plain type is read by absolute address. *MWCC.*
- **SDK macros.** Packet words built with `SCE_GS_SET_XYZ` and its like match where hand-written shifts do not.
  *MWCC.*
- **Check the shared types before trusting a draft's private ones.** A draft with its own structs gave the same code
  once it used the shared ones, which the other game's copy already did. *All compilers.*

## Which compiler build and level

- **`slt $at / beqz $at / lui $at` dates the compiler.** 3.0b38 and later write it; 3.0, 3.0.1 and 3.0.3 never do
  (they use `v0` when the next instruction is `lui $at`). *MWCC.*
- **Try 3.0b38 when** the original keeps the addresses of a local struct's members in saved registers
  (`addiu sN, sp, off` then `sh v0, 0(sN)`), or builds struct offsets with `lui`/`ori`. Try the whole file:
  `try.py ... --cc mwcps2-3.0b38-030307 --flags "-O3 -str readonly"`. If every finished function in the file still
  matches, give the file that `// cc:` line. Several lobby and web-page files match whole at 3.0b38. *MWCC.*
- **A few functions need another build than their file** (for example `mwcps2-3.0.3-020716`). Give them their own
  file with that `// cc:` line only if the build stays identical. *MWCC.*
- **One original source file is one file here, in the original's order.** MWCC changes a caller when its callee is
  `static` and defined above it; ee-gcc changes a caller when it has already compiled the callee in the same file.
  Before anything else, list the callees near the function in the game and compare with where our files define them.
  *All compilers.*

## `try.py` passes but the build or link fails

`try.py` is fast because it compiles one function and masks relocations. So it cannot see these. Build the programs
you touched (`tools/build.py f1.netwk f2.netwk`, a few minutes) before the full clean build.

- **Two stores to one symbol at different offsets, in the wrong order.** `try.py` masks the offsets, so it passes;
  the full build catches it. Never skip the full build before landing new matches.
- **C that calls a function or data in another program** needs a line in that program's symbol list. In File 2 an
  address name does not link by itself either: it needs its line too. Check names a draft made from `gp` offsets
  against that program's own `gp`.
- **Switch tables.** When a function with a switch moves to C, delete its jump table's data copy in the same commit.
  Copies sit in `src/*_ptr_tables*` files and also under `libraries/`. Zero or unaligned words after the table go with
  it, unless the data after it starts on a 16-byte boundary. Check the table's targets against the function's own
  address range before deleting it. Name data by the same address symbols the original assembly uses.
- **"Invalid or overlapping game table".** The assembly names members of a data table the function reads, and the
  build took the lowest name for the switch table's place. Give that table `size:` on its line in the symbol list (File
  2: on its line in the shared list).
- **A File 1-only struct member breaks File 2's compile of a shared file.** Put the function in an `_f1.c` file or
  under `#ifndef VERSION_F2`.
- **Two headers with one include guard** silently skip each other.
- **A `#define` holding a raw address** outside a function counts against the folder, and `ratchet.py --add` does not
  cover it. Write the address inside the function, or give the thing a symbol name.
- **A local array of 8 bytes or less with initial values** makes small data the build refuses. Copy from the game's
  constant instead.
- **A 16-byte char array** the compiler puts on a 16-byte line can shift data. Try `char[12]` and a separate field.

## Genuine form versus trick

A match only counts when the C is something a programmer could have written. Odd forms that pass this test stay in
the code, each with a `match:` comment above it that says what it forces and what differs without it
([STYLE.md](STYLE.md)). Forms that fail it send the function back to a draft.

**Genuine: keep, with a `match:` note.**

- A local pointer or alias to a global or member (`SystemSave *sv = &gSystemSave;`).
- A local assigned twice; locals declared in an inner block.
- A real library macro, as the library's own source has it.
- A type the data really has: `volatile`, `const` or an enum where the evidence shows it.
- A compiler quirk with a sound explanation, such as `y + 0` for a sign extension.
- A per-function optimisation level, and a file's compiler build.
- Metrowerks optimiser pragmas (`opt_propagation off`, `opt_loop_invariants off`, `opt_common_subs off`,
  `tailcall off`): these are compiler settings, like the optimisation level.
- An unused leftover local, or a dead statement such as `s = NULL;` after a call, but only when the compiler's own
  pass dumps prove that the temporaries or the statement existed there. The note cites the proof.
- A caller-side declaration that disagrees with the callee's definition, when the function matches exactly and the
  original's callers were compiled against that other declaration.

**Trick: back to a draft.** Put the function back to assembly, keep the C under `#ifdef NON_MATCHING` with a note
saying what the trick forced.

- `do { } while (0)` that is not the library's real macro, and any loop wrapped around a single load.
- `volatile` that the variable does not have.
- No-ops with no explanation, and dummy temporaries that carry no meaning (unless proved as above).
- Inline assembly.
- Flags that change the program's data, such as `-fexceptions`.

An honest count is worth more than a higher one. When you cannot tell which side a form is on, leave the function a
draft and say why in its note.

## Ask the compiler why

When forms stop helping, read the compiler's own trace before you try more of them.

- **ee-gcc 2.96 prints its scheduling.** Compile a scratch copy with `-dS -fsched-verbose=6` (and `-dR` for the pass
  before register allocation). The `.sched2` file lists each instruction's priority and the instructions that wait on
  it, then each pick. Two instructions swapped at equal priority are settled by which has more instructions waiting
  on it; after register allocation every store through a pointer waits on every load from the stack. If that count
  decides, no statement order or type will move it (mwPlyFxGetLumiPrm: 5 against 3). *ee-gcc 2.96.*
- **ee-gcc 2.9 prints its loop pass.** `-da` writes a `.loop` file (into the folder you compile from): which counters
  it found, which addresses it joined ("giv at A combined with giv at B") and "Reversed loop". A loop that counts up
  to a constant and never reads its counter is turned round to count N-1 down to 0 (`bgez`); `bnez` from N means the
  source counted down. Turning a loop round also changes which stepped addresses are joined (SHA1_Update).
  *ee-gcc 2.9.*
- **A `case N:` label beside the default makes the default's block a join.** `switch (mode) { case 0: default: ...`
  costs no instruction, but the compiler then forgets what the registers held on the way in: a constant the test
  loaded is loaded again in the default's arms (while a `case` that stores its own constant still copies the
  test's register), and an argument register is set again from its saved copy before the first call. Without the
  label the constant gets a register of its own once it is used four times. Matched
  select_position_node_query_mode in both games, where every agent before had needed a pragma. *MWCC.*
- **MWCC's register rules, from its own source.** Read from the decompiled compiler (the mwcc-decomp
  project: `src/psp/backend/Coloring.c` and `CodeGen.c`, `src/psp/optimizer/IROUseDef301.c`).
  1. Every value has a number: arguments, then declared locals in declaration order, then the optimiser's
     temporaries in the order made (`?:` values, hoisted addresses, shared sub-expressions), then one new object
     for each further life of a local used for two things, then the code generator's temporaries, then what the
     back end lifts out of loops.
  2. A local used for unrelated things is split into lives. The life EARLIEST in the code keeps the declared number;
     the others get new numbers, the life latest in the code the lowest of them.
  3. Colouring: values with fewer than 25 overlapping values are taken first, in rising number, and coloured LAST
     in falling number; so among them the last made gets the lowest free register (v0, v1, a0... or s0, s1...).
     Locals that live across calls overlap about 19 physical registers and wait for a second round, where the same
     holds: **the last declared gets s0**. A value still too crowded at its turn waits again and is coloured before
     them all.
  4. Two values joined by a copy are merged into one before colouring and keep one of the two numbers, not always
     the declared one (a byte local merged with the int copy made for a comparison took the copy's early number;
     a count merged with the optimiser's copy took the copy's later one). Read which from the trace.
  5. Which values are "too crowded" decides more than the numbers do. Two values that live through the whole
     function (a room number and a count read once and used by two loops) overlap everything. Numbered LOW (locals
     declared first) they wait a round and are coloured first: the lowest registers (v1, a0 in a leaf function).
     The same two values hoisted by the optimiser have high numbers, are taken at their turn, and land in the middle.
     So the lowest registers held for a whole function mean declared locals, declared early.
  6. Further lives of a reused local are numbered in the order the variables first appear in the code (not the
     declaration order). A value that has the same register in two separate stretches, while its neighbours'
     registers change, is two declared locals (type0 / type1), not one local used twice.
  What to do with it: to move a value DOWN the registers give it a late number (let the compiler make it, or use a
  local's second life); to move it UP give it an early one (a local of its own, declared early, first used there).
  A local set by `?:` cannot be placed by its declaration (write if / else). A pointer local for an address the
  compiler would lift out of a loop itself is numbered too low (leave the local out). `a = x;` is replaced by x at
  every use; write the second read (`a = obj->items[j];`) when the original passes the copy. *MWCC.*
- **Read the order the compiler really used.** The native build of mwcps2-3.0b52 (the one `MWCC_NATIVE=1` uses)
  prints its passes to stderr when `MWCCPSP_TRACE=1` is set: the optimiser's code after each pass (`== IRO ...`,
  with the objects named, so you can see which local became which temporary), the instructions after each back-end
  pass with value numbers (`r0:38`), and one `color2: class 0 node N color C` line per value in the order they
  were coloured (colour 2 is v0, 16 is s0). Compile a copy of the file cut off after the function, so its trace is
  the last one. First check that b52 and the file's own build (b38 for the menus) give the same code for the
  draft; when they do the trace is exact, otherwise use it for numbers and order only. `#pragma schedule off` in a
  scratch copy shows the order the instructions were made in. Five rows that had been "registers only" for days
  matched this way on 2026-12-24 (draw_collection_grid_of_sixteen, func_0055DF80, combine_char_specific_items in
  both games). *MWCC.*
- **Ask the model which numbers the original had.** A small model of the colouring (liveness, overlaps, copy
  merging, the scans with 25 registers, the colours), run on the trace's instructions, gives the same register as
  the compiler for every value. With it you can ask "what if this value had another number": give the values you
  care about every order, and keep the orders that produce the original's registers. The answer is a list of
  facts about the original source ("the address is numbered below the value", "this pointer is numbered after
  the cases' own values"), and each fact names a form: declared earlier or later, a local or the compiler's own
  temporary, shared in the first optimiser pass or the second. Three rows nobody had closed in four runs matched
  this way on 2026-12-24 (func_005638A0, start_character_wheel_turn, func_00562A20). *MWCC.*
- **Level 4 runs the optimiser's sharing pass twice, and that renumbers values.** At `optimization_level 4` the
  values shared in the first pass that are plain reads of a global (a work pointer) are put back and shared again
  in the second pass, so they are numbered AFTER every address and value shared in the first. A pointer read at the
  top of a function and used in several cases then takes a late scratch register (a2) where level 3 gives it v1,
  and the pointer of each small block is coloured before the block's own addresses. Signs that a level 3 draft
  wants level 4: the pointer read first is in the wrong register and every test's register follows it; the base
  pointer and a field's address in one block swap (a0 / a1). A draft can score WORSE at level 4 until its other
  forms are right, so try level 4 again whenever a "registers only" row is stuck. *MWCC.*
- **A value shared across a join is the optimiser's; one shared down a straight path may be the back end's.** The
  back end shares a repeated load only along blocks with one way in; where two paths meet (a case entered by the
  switch and by falling in from the case above) only the optimiser can know the value is still there. Use this
  to tell which kind of value the original had: it decides its number. *MWCC.*
- **The cheaper operand of a float `+` goes first, and a literal is cheaper than a local.** The front end swaps
  the operands of `+` when the left one costs more (a literal costs 0, a variable or a read 1, an operator the
  larger of its operands, or one more when they are equal). `(right - *tx) + e->w` with a float local `right`
  becomes `e->w + (right - *tx)`; with the literal `650.0f` it stays. MWCC loads a whole-number float literal as
  `li; mtc1; cvt.s.w`, which looks like a converted int local and is not one. *MWCC.*
- **The dearer operand of `-` is worked out first.** For `a - b` the code generator makes b first when b costs
  more than a + 2 (a call inside b does it), and loads a constant a after it:
  `(0x68 - measure(msg[i]) * 9) / 2` in one statement makes the product before it loads 0x68; with the call's
  result in a local first, 0x68 is loaded first and the two scratch registers swap. *MWCC.*
- **More values than registers: which ones get the scratch registers.** When more values are live at once than the
  compiler has registers (a big function with no calls, every case of a switch with its own loops), the colouring
  gets stuck and takes out "spill candidates": the value with the lowest uses / overlaps, ties going to the HIGHEST
  number. They are coloured last (a saved register, or the stack). What is left at the most crowded place is
  coloured FIRST, in falling number, and fills v1, a1 ... t9; the same rule then gives each case's own values the
  lowest register free there. Read from the original:
  - the values in the scratch registers from the highest down are the lowest-numbered ones: declared locals in
    declaration order. A table's address in the LAST scratch register, below every local, is a pointer local
    declared first (`lists = D_0035DA40;`): as the compiler's own lifted address it has the highest number, wins
    every tie and is thrown out as a spill candidate instead of the value the original threw out;
  - a counter of the most crowded loop that sits among the long-lived locals is a local of its own, first used
    there (its declared number); the loop's other counters in saved registers are later lives of locals first used
    in an earlier case;
  - a byte accumulator that takes a different register in every case, always after the counters, is ONE local used
    by every case (each later use a new life), not a block local per case (block locals get low numbers and take
    scratch registers);
  - later lives are numbered local by local in the order the locals first appear, so "outer counter before inner
    before accumulator" in the saved registers gives which local runs which loop.
  `scratch/fb-sub3/sim.py` runs the compiler's colouring again on a trace's code (it reproduces the first round
  exactly and the second with k = 23) and prints each stuck point with the candidates and their overlaps
  (`sim4.py`); `tpl.py` + `srch.py` then search "which local runs which loop" and the declaration order.
  Matched Unlocks_CheckAll (545 instructions, 478 words off by position) on 2026-12-24. *MWCC.*
- **A member's address lifted out of a loop WITH its offset.** In a loop the compiler sorts an address sum under
  a read into "unchanging parts first, constants last" and lifts only the unchanging parts: `gPlayers[no].member`
  lifts `gPlayers + no * size` and keeps the offset in the load. When the original lifts the whole address
  (`addiu a3, a3, 0xBB0` before the loop, `lbu v1, 0(a3)` inside), there is a conversion between the address and
  the read, which this build does not look through: `*(u8 *)(u32)&gPlayers[no].member` (form proven, spelling
  unknown; the same form as PAGE_OBJ_BY_SLOT). Source: the decompiled compiler, `IroLoop.c` func_00591860. *MWCC.*
- **`slti $at` against `slti` into a register.** `i <= 5` tests through $at, `i < 6` through a register; check
  every loop test of a draft against the original before reading anything else from its registers. *MWCC.*
  scratch copy shows the order the instructions were made in. `scratch/fb-main4/colord.py` lists the colouring
  order with each value's name and first instruction, and `pos.py` scores a variant word by word at the same place
  (a better score than the aligned difference when only registers differ). Five rows that had been "registers only"
  for days matched this way on 2026-12-24 (draw_collection_grid_of_sixteen, func_0055DF80,
  combine_char_specific_items in both games). *MWCC.*

## When to stop

Cap each attempt at about 20 minutes or 6 tries, then leave the draft under its guard with a note that says exactly
what differs and what you tried. A note like "registers swapped" helps nobody; "the count is in a0, the original has it
in t5; tried every declaration order of these five locals" lets the next person start where you stopped. A function
is parked only after a compiled attempt: reading the assembly is not an attempt.

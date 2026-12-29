# Matching habits

Compiler habits proved on this code, by what `tools/try.py -v` shows. MWCC is Metrowerks 3.0 (game code), ee-gcc is
Sony's GCC, 2.9 or 2.96 (libraries). A habit without a compiler is for MWCC, and untested on the others.

## Before you try forms

- Look for existing C first: the other game's copy, or another program of the same game, since overlays share code. Then
  `tools/donors.py --function NAME`. Open a donor with the same name even when its score is low.
- `try.py` compares word by word, so one missing instruction makes every later word differ. Align the two sides with a
  diff before you judge the distance.
- Check each call's argument registers. A value in `a1` or `a2` for no reason is often an argument you don't pass. If
  the callee reads `a1` on entry, it takes a second argument.
- Compare instruction kinds before registers. If the kinds differ, look for a missing block, a wrong type or a wrong
  optimisation level. Declaration order won't help.

## Registers swapped, everything else the same

### Where a local is declared

- Top-level locals: a later declaration gets a lower register. Read the original's registers from highest to lowest for
  the declaration order.

  ```c
  /* original: pat in s4, s in s3, m in s2, left in s1, len in s0 */
  u8 *pat; u8 *s; int m; int left; int len;
  ```

- A local declared in a block behaves differently. If two halves of a loop have crossed registers, declare the locals in
  the loop: `for (...) { s32 hours; s32 mins; ... }`. Try this with optimisation level 4 as well.
- A `u16`, `u8` or `s16` local that needs masking takes the lowest register, wherever it is declared. Make it an `int`
  and mask in the expression: `c = (src[0] << 8 | src[1]) & 0xFFFF;`.

### Locals and temporaries

- A local assigned once is folded into the expression. Assign it twice to keep it:

  ```c
  n = w->used; p = base; p += n * 0x98; n = w->nbufs;
  cmd = n0 >> 4; cmd = 0x4F000000 | (cmd & 0xFFFFFF);
  ```

  A last value that the original keeps in a temporary is stored directly: `sque_w_idx[0] = (i + 1) % 32;`.
- The first-declared scratch local takes the lowest register, the others go down from the top one.
- A value the compiler hoists can't be moved. Give it a local (`pi = &out[i];`, `last = n - 1;`), then try declaration
  orders.
- A local assigned in a loop test gets its register before the temporaries: `for (i = 2; (slot = i) < 16; i++)`.
- In a function without calls, `t0` to `t9` and then `s0` up hold the locals in declaration order from highest to
  lowest, then the temporaries in the order they were made. This doesn't explain every order.

### Loops and counters

- A register that holds one thing early and a counter later may be one variable. If two loops share a counter, try one
  each.
- A late loop's counter may share a register with a parameter that is dead by then.

### Pointers, indexes and casts

- `const` on a pointer table or local pointer changes register choice.
- `r = &gRoomRecords[i];` for the body but `j < gRoomRecords[i].count` in the inner test hoists the count early.
- Indexing the table each time (`gRoomRules[row].lo = lo;`) puts the address registers below the locals'.
- Write a shared expression out instead of using a local when one store uses `base + offset` and another a pointer
  register to the same element.
- `table[n - 2].member[(s8)table[n - 2].cur]` reads the cursor first and adds the member's offset last. Without the cast
  the order is the other way. Odd addresses near one table are usually `table[n - k].member`.
- An address kept in a saved register is often a pointer local for `&local.member`.
- A second pointer to the same global shares the first one's register at level 4, but addresses reached through it are
  worked out again.
- Reading a value into a local before a call's set-up keeps its pointer off the argument registers.

### Types and calls

- MWCC knows which registers a `static` callee defined earlier in the file leaves alone. Signs: a caller-saved
  register live across a `jal`, a call whose argument register is never set, an argument set before the last store. If
  nothing else calls the callee and it sits just before the function, make it `static` in this file.
- A `const u8` or `const u16` parameter is masked once on entry, a plain one at each use.
- For an inline with a narrow parameter, take an `int` and narrow it inside:
  `static inline int IsSjisLead(s32 c) { u8 b = c; ... }`.
- `cond ? TRUE : FALSE` with enum constants compiles to a branch or `li` and `movn`. With 1 and 0 it is `xor` and
  `sltiu`.
- A `u16` parameter changes how the caller loads its arguments. Change the definition too, and check that the callee
  still matches.
- A function that returns a value but doesn't end in `return` never uses `v0` as scratch.

## Instructions short, long, or in the wrong delay slot

- Short by a few instructions: a `return` where you wrote `break`. In a void function an early `return;` stops the
  compiler filling the delay slot after a branch, keeps a branch for each empty case and keeps a dead copy before a
  branch target. Try `default: return;`, `return;` in the cases that do nothing, then `return;` instead of `else`.

  ```
  beqz x / nop / li v1,5 / b end / sb v1     ->  if (...) { y = 5; } with a return elsewhere
  b end / nop  repeated                       ->  empty cases written as  case 3: return;
  ```

- Only the first exit by address gets `li v0,N` in its delay slot when several return N.
- Too long and full of `b end; nop; ld ra`: no early returns. Nest the ifs.
- A repeated `li reg,N` before a store: `case N:` falls into `default:`.
- Switch tests come out in reverse source order. An empty `case 0:` placed last gives the leading `beqz`.
- A block at the function's end that is jumped to and jumps back:
  - to a loop's test: the set-up is at the end of each half of an if/else, and the loop is `for (; i < n; i++)`
  - to straight code: a loop whose body does the same on every pass, such as `for (i = 0; i < 1; i++)`
- `slti $at` in a loop test: `i <= 11`. `slti` into a register: `i < 12`.
- `if (x)` and `!x` on a `u8` or `u16` just read test the register. `x != 0` masks it again.
- A constant stored to a `u8` or `u16` local is `daddiu`, to an `int` `addiu`.
- `a = b = c = 0;` on `u16` locals gives one `andi x, $zero, 0xFFFF` and copies.
- `(f32)size` in one use and `size` in the other stops the compiler sharing the conversion.
- A `beq` with a different target in a draft of the right length: a wrong case body.
- A smaller frame than yours: a smaller local buffer.
- m2c hides arguments past `a3`. Read `t0` and `t1` before `sprintf`-like calls.
- ee-gcc 2.9: `do { } while (0)` counts as a loop. The next label is aligned with a `nop` and uses count twice. Use it
  only where the library's own source has that macro.
- ee-gcc 2.9: a failure exit moved behind the next one is the `else` of nested ifs. Exits at the very end were plain
  blocks in a loop.

## Loads and stores in another order

- ee-gcc 2.96: nearly always a wrong member type. A load moves ahead of an earlier store only when their types differ,
  so an `int` that is really an enum or pointer changes the order. Test it with casts in a copy: `*(T *)&dst->m = *(T
  *)&src->m`. If the types are right and it is a CRI function, see [KNOWN_GAPS.md](KNOWN_GAPS.md).
- ee-gcc 2.9: `char *`, `const char *` and `unsigned char *` are three types, for stack locals too.
- ee-gcc: a `volatile` member keeps its store in place. Use it only where the data is volatile.
- Stores to globals in an odd order: try the statement orders with a script.
- Two loads swapped in `+=`: wrong signedness. `u32 += s32` loads the right side first, `u32 += u32` the left.
- The original writes array elements directly and yours keeps addresses in registers: it used two views of the memory,
  such as `d.x = ...;` and `((f32 *)&d)[0] += ...;`. Try both views for first stores, reads and last stores.
- A pointer copied through another pointer type stays separate. A copy of the same type is folded.
- In `a & b`, the side with a conversion goes first. `1 << n` against a `u32` table works out the mask first. If the
  address comes first, the table is `int`.
- A `u16` local compared with a byte is converted, and the conversion is lifted out of the loop as a temporary. An `int`
  local isn't.

## Float registers

- An `extern f32 D_...` read through `gp` is often a literal. The linker merges equal literals from all programs. If the
  four bytes are a round value used by unrelated files, write the literal.
- A float passed to an int parameter: the conversion is hoisted out of a loop only for a 32-bit parameter.
- Two independent float assignments in a branch come out in the other order. Swap them.
- A float local changes operand order: `len = strlen(name); x += len / 2.0f * width;` with `len` an `f32`.
- The cheaper operand of a float `+` goes first. A literal costs less than a variable or read.
- `a - b` works out `b` first when `b` is much dearer, for example with a call in it. Put the call's result in a local
  to load `a` first.
- MWCC loads a whole-number float literal as `li; mtc1; cvt.s.w`. It isn't a converted int.

## A value worked out again, or kept too long

- The original keeps a value across branches or calls and yours repeats it: optimisation level 4. Signs are `n * 0x964`
  worked out once for the function, or `addiu rX, sp, N` made once and used after calls. Try it early, with
  `--flags "-O4,s -str readonly"`:

  ```c
  #pragma push
  #pragma optimization_level 4
  ... the function ...
  #pragma pop
  ```

- Level 4 shares values twice, and plain reads of a global are numbered after the first pass's values. A pointer read
  at the top then gets a late scratch register (`a2`) where level 3 gives `v1`. A draft can score worse at level 4
  until its other forms are right.
- At level 4, two equal constants set in one block become a copy (`daddu a1, a3, zero`).
- A table pointer assigned in the block that uses it is folded to absolute addresses. One block further out it keeps a
  register.
- An address worked out again although an earlier block has it: the block names it twice. With `start = &first[r];`,
  `for (k = *start; ...)` reuses the address, and `for (k = first[r]; ...)` with `*start` inside the loop works it out
  again.
- Big offsets: scale the index in its own step.

  ```c
  idx = focus; idx *= 4;
  item = *(BrowserObj **)((u32)work->pageObj + idx);   /* match: (work + offset) + index */
  out = (u8 *)((u32)buf + 0x100000);                   /* match: constant loaded early */
  ```

- `((T **)base)[i]` adds the offset first, `*(T **)&bytes[i * 4]` the index first.
- A loop lifts `gPlayers + no * size` and keeps the member's offset in the load. If the original lifts the whole
  address, there is a conversion in between: `*(u8 *)(u32)&gPlayers[no].member`.

## Addresses and data forms

- An `extern` of 8 bytes or less is read through `gp`. For an absolute address, declare an open array
  (`extern u8 name[];`). Its loads are also hoisted out of loops.
- A global read again after each store, as if `volatile`: give the object its real size, over 8 bytes. The size needs
  evidence. The pad words are `[4][12]` because each pad's record is 0x30 bytes.
- `static inline s16 f()` sign-extends where it returns. Returning `s32` into an `s16` member narrows at the store.
- A table read through a cast from another type keeps its pointer in a register.
- Build GS packet words with the SDK macros (`SCE_GS_SET_XYZ`).
- Use the shared types. A draft's private struct can hide the difference.

## Which compiler build and level

- `slt $at / beqz $at / lui $at` is 3.0b38 or later. 3.0, 3.0.1 and 3.0.3 use `v0`.
- Try 3.0b38 when addresses of a local struct's members are in saved registers (`addiu sN, sp, off`, `sh v0, 0(sN)`),
  or struct offsets are built with `lui`/`ori`: `try.py ... --cc mwcps2-3.0b38-030307 --flags "-O3 -str readonly"`. If
  every function in the file still matches, give the file that `// cc:` line.
- A function that needs another build than its file gets its own file.
- Keep functions in the original's order. MWCC changes a caller when its `static` callee is defined above it, ee-gcc
  when it has already compiled the callee.

## `try.py` passes but the build or link fails

- `try.py` masks addresses, so two stores to one symbol at swapped offsets pass. The full build finds them.
- C that uses a function or data of another program needs a line in its own program's symbol list. In File 2 address
  names need one too.
- When a function with a switch moves to C, delete the jump table's data copy (`src/*_ptr_tables*`, sometimes
  `libraries/`), with the zero words after it unless the next data starts on a 16-byte boundary.
- "Invalid or overlapping game table": give the data table the function reads a `size:` on its line in the symbol list.
- A member only File 1 has breaks File 2's compile of a shared file. Use an `_f1.c` file or `#ifndef VERSION_F2`.
- Two headers with one include guard silently skip each other.
- A `#define` with a raw address counts against the folder, and `ratchet.py --add` doesn't cover it.
- A local array of 8 bytes or less with initial values makes small data that the build refuses. Copy from the game's
  constant.
- A 16-byte char array can shift data. Try `char[12]` and a separate field.

## Genuine form versus trick

A match counts when a programmer could have written the C. Odd forms need a `match:` note.

Genuine:

- a pointer or alias to a global or member
- a local assigned twice, or declared in an inner block
- a library's own macro
- `volatile`, `const` or an enum where the data shows it
- a per-function optimisation level, a file's compiler build, and the optimiser pragmas (`opt_propagation off`,
  `opt_loop_invariants off`, `opt_common_subs off`, `tailcall off`)
- an unused local or dead statement, if the compiler's dumps prove it was there
- a caller's declaration that disagrees with the callee, if the original's callers were compiled that way

Trick:

- `do { } while (0)` that isn't the library's macro, or a loop around a single load
- `volatile` on data that isn't
- no-ops and dummy temporaries without proof
- inline assembly for ordinary instructions
- flags that change the program's data, such as `-fexceptions`

Put a function that needs a trick under `#ifdef NON_MATCHING` and say what the trick forced.

## Reading the compiler's trace

### ee-gcc

- 2.96: `-dS -fsched-verbose=6` writes `.sched2`, with each instruction's priority and the ones waiting on it. At equal
  priority the one with more waiting goes first. If that decides the order, no statement order or type changes it.
- 2.9: `-da` writes `.loop`. "Reversed loop" is a counter that is never read, turned to count N-1 down to 0 (`bgez`).
  `bnez` from N was counted down in the source.

### MWCC

The native build of 3.0b52 (`MWCC_NATIVE=1`) prints its passes with `MWCCPSP_TRACE=1`: the code after each optimiser
pass, the instructions with value numbers (`r0:38`), and one `color2: class 0 node N color C` line per value (colour 2
is `v0`, 16 is `s0`). Cut the file off after the function. If the file uses another build, check that both give the
same code. `#pragma schedule off` shows the order the instructions were made in.

How registers are chosen, from the mwcc-decomp project (`Coloring.c`, `CodeGen.c`, `IROUseDef301.c`):

1. Values are numbered: arguments, locals in declaration order, the optimiser's temporaries in the order made, further
   lives of reused locals, the code generator's temporaries, then what is lifted out of loops.
2. A local used for unrelated things is split into lives. The earliest in the code keeps the declared number. The
   others get new ones, the latest in the code the lowest, local by local in order of first use.
3. Values with fewer than 25 overlapping values are taken in rising order and coloured in falling order, so the last
   made gets the lowest free register. Locals that live across calls wait for a second round with the same rule: the
   last declared gets `s0`. Values still too crowded wait again and are coloured first.
4. Two values joined by a copy are merged and keep one of the two numbers. Read which in the trace.
5. With more values than registers, the one with the fewest uses per overlap is spilled, ties going to the highest
   number. Spilled values are coloured last.

From that:

- To move a value to a lower register, give it a late number: let the compiler make it, or use a local's second life.
  To move it higher, give it its own local, declared early.
- The lowest registers held through a whole function with many overlaps are locals declared first.
- One register in two separate stretches, with changing neighbours, is two locals.
- A `?:` result can't be placed by its declaration. Use if/else.
- A pointer local for an address the compiler would lift itself gets too low a number. Leave it out.
- `a = x;` is replaced by `x`. Write the second read (`a = obj->items[j];`) when the original passes the copy.
- An accumulator that changes register in every case of a big switch is one local, not one per case.
- A table address in the last scratch register, below every local, is a pointer local declared first.
- A `case N:` label beside `default` makes the compiler forget what the registers held: constants are loaded again and
  arguments set again before the first call.
- A value shared where two paths meet comes from the optimiser. One shared down a straight path may come from the back
  end.

## When to stop

After about 10 different tries without progress, leave the draft under its guard. Write what differs and what you tried:
"the count is in `a0`, the original has it in `t5`; tried every declaration order of these five locals".

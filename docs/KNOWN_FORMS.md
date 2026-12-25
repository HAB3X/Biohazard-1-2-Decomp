# Known forms: proven, but the original's spelling is unknown

Some functions match only when the C has a certain form, and the compiled code proves the original had that form,
yet several ways of writing it give the same bytes. We then cannot tell which one the programmer used. The tree
keeps the smallest or likeliest spelling, with a `match:` note that says so, and this page lists every such place.

This is different from a trick. A trick is a form with no reason to exist except to steer the compiler, and it
sends a function back to a draft ([Matching habits](MATCHING_HABITS.md), last section). A known form is ordinary C
whose presence the game's own code shows. If you find evidence for one spelling (another game's copy with debug
information, a vendor header, the same habit in matched code), change the code and take its line off this page.

| Function | Where | Games | What is proven | What is not known |
|---|---|---|---|---|
| `get_CA_size` | `src/online/secure_web/lb_t.c` | both | The index lived in memory: the game stores 0 on the stack and loads it again. | How the original forced it there. The tree reads the local through a cast of its own address (`*(int *)&i`); a union or a `volatile` local compile the same. |
| `func_006AF1D0` | `src/online/disc_check/inetdnas_f2.c` | File 2 | A local that is never set is loaded from its stack slot, so it lived in memory. | The same: cast, union or `volatile`. |
| `mask_dictionary_terms` | `src/online/lobby/chat/chat_window.c` | both | (1) The word loop stands inside an outer loop on the same test, which runs once: the first-word test sits in a block at the function's end, where a loop's test goes. (2) The text's and the word's addresses each pass through a number once. (3) The byte after a match is read through its address taken as a number. | (1) `while` outside and `for` inside, the reverse, or a `goto` to a check at the end. (2) Which use carried each conversion: the tree puts them on the two `strlen` arguments. |
| `read_response` | `libraries/sony/libhttp/scehttp.c` | both | Two of the failure paths were written out in place (free, clean up, return) instead of jumping to the shared `fail`: the compiler joins the copies again, but the stack layout differs. | Which two. Nine pairs of failure sites give the game's code; the tree uses the pair that stands beside exits already written out. |
| `reset_typing_engine` | `libraries/access/ask_kana_kanji/kana_reset.c` | both | Two words with no name of their own are set through the variable before them: the compiler keeps exactly those stores in source order, which it does only for an access past a name's declared size. | The original's expression. The tree writes `(&X)[1]` and `*(s16 *)(&X + 1)`; twenty declared types that span the words do not keep the order. |
| `Effect_Draw` | `src/engine/drawing/effect_draw.c` | both | The difference vector is filled through a float view of it, and the frame table is read through a cast where it is used: plain member and array access compile to other code. | The original's types for the two objects. The casts (`((f32 *)d)[n]`, `(s16 (*)[16])`) are the smallest forms. |
| `Shop_GroupMovies` | `src/menus/collection/listscreen_f2.c` | File 2 | The count's address and the row's address are worked out separately, which the compiler does only when the two index expressions differ. | How they differed. The tree indexes one with `(s16)j` and the other with `slot`. |
| `build_extra_item_lists` | `src/menus/collection/lists_f2.c` | File 2 | A counted loop stood round the store of -1 to the first list, with a pointer that never moved: the compiler lifted the store into a block at the function's end and dropped the empty loop. | The count. 1, 2, 3, 16, 20, 60 and 240 all give the game's code; the tree writes 60, one list's length. |

## How to check one

Each entry's `match:` note names the forms that were tried. To test another spelling, copy the file, change the
one expression, and run `python3 -I tools/try.py <game>.<program> <copy>.c <function>`: a spelling that belongs to
the form prints `OK`, one that does not shows the words that differ.

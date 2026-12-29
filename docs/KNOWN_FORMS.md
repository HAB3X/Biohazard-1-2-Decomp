# Known forms

The compiled code proves that the original had a certain form in these functions, but several spellings give the same
bytes. The tree has the smallest or likeliest one, and a comment at the place says so. If you find evidence for a
spelling, change the code and remove the row.

| Function | File | Games | Proven | Unknown |
|---|---|---|---|---|
| `get_CA_size` | `src/online/secure_web/lb_t.c` | both | The index is stored on the stack and loaded again. | What forced it: `*(int *)&i`, a union and `volatile` give the same code. |
| `func_006AF1D0` | `src/online/disc_check/inetdnas_f2.c` | File 2 | A local that is never set is loaded from its stack slot. | The same. |
| `mask_dictionary_terms` | `src/online/lobby/chat/chat_window.c` | both | The word loop is inside an outer loop with the same test. The text's and the word's addresses each pass through a number once. The byte after a match is read through its address as a number. | Which loop is `while` and which `for`, or a `goto`. Which use has each conversion. |
| `read_response` | `libraries/sony/libhttp/scehttp.c` | both | Two failure paths clean up and return in place instead of jumping to `fail`. | Which two. Nine pairs match. |
| `reset_typing_engine` | `libraries/access/ask_kana_kanji/kana_reset.c` | both | Two words without a name are set through the variable before them. | The expression. The tree has `(&X)[1]` and `*(s16 *)(&X + 1)`. |
| `Effect_Draw` | `src/engine/drawing/effect_draw.c` | both | The difference vector is filled through a float view, and the frame table is read through a cast. | The types of the two objects. |
| `Shop_GroupMovies` | `src/menus/collection/listscreen_f2.c` | File 2 | The count's address and the row's address are worked out separately, so their index expressions differ. | How they differ. The tree has `(s16)j` and `slot`. |
| `build_extra_item_lists` | `src/menus/collection/lists_f2.c` | File 2 | A counted loop is around the store of -1 to the first list, and its pointer never moves. | The count. 1 to 240 give the same code; the tree has 60. |

To test a spelling, copy the file, change the expression and run
`python -I tools/try.py <game>.<program> <copy>.c <function>`.

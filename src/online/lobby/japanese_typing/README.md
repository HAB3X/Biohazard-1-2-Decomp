# Japanese typing

**You are in:** [start](../../../README.md) > [src](../../..) > [online](../..) > [lobby](..) > **japanese typing**

**This folder:** Turning typed letters into Japanese.

## How it works

- Turns letters a player types into Japanese writing (kana into kanji).
- The typed text is split into clauses; for each, the player picks one of the candidates, and the clause is settled before moving on.
- The work is done by ACCESS's kana-kanji library (libraries/access/ask_kana_kanji).

Built into NETWK.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [kana_conversion.c](kana_conversion.c)

| Function | What it does |
|---|---|
| `sk_conv_init` | Clears everything the keyboard keeps about a conversion in progress (the candidate chosen, the candidates, the clause and the text before and after it: 0x514 ... |
| `cmd_henkan` | Starts converting the typed kana, when the player presses the convert key |
| `cmd_muhenkan` | Steps the conversion back to plain hiragana, when the player presses the no-conversion key: when the clause has more than one candidate it asks the engine for ... |
| `handle_convert_key` | What the convert key does |
| `kbd_yn_kigou_kakutei` | Settles the chosen symbol (the clause) into the typed text: inserts it at the cursor, moves the cursor on and clears the kana and the converting mark |
| `kata_kouho_set` | Puts the engine's cursor back on the candidate the clause had |
| `get_kouho_suu` | Answers how many candidates the clause has, at least 1 |

### [kanji_candidates.c](kanji_candidates.c)

| Function | What it does |
|---|---|
| `kouhogun_table_set` | Copies candidate i's text to line i of the candidate window unless it is empty; a text longer than CAND_SHOWN_BYTES is cut there and ends in three dots (the ... |
| `yn_kouho_work_set` | Makes candidate line `line` the symbol number first + line, for choosing a symbol (the entry's first byte, which holds the engine's value for a kanji, holds ... |
| `yn_kigou_inbuf_set` | On a symbol board: copies the symbol that is highlighted (candIdx) into the current clause and into the typed kana |
| `load_page_of_choices` | Loads the page of candidates that starts at candidate `start` into kouho_work and the window's lines: forwards through the engine's candidates (backwards 0) or ... |
| `load_first_page_of_choices` | Loads the first page of candidates of a new conversion (the first is the clause as it stands, the next ones come from the engine) into kouho_work and the ... |
| `cmd_prev_kouho` | Steps to the previous candidate (from the first it goes round to the last), turning the page of CANDS_PER_PAGE candidates when it leaves it, and copies the ... |
| `cmd_next_kouho` | Steps to the next candidate (from the last it goes round to the first), turning the page of CANDS_PER_PAGE candidates when it leaves it, and copies the chosen ... |
| `cmd_prev_bun` | Goes back to the previous clause: settles the current one (apiask_25_FirstKakutei writes the settled text into the keyboard's settled-text buffer, D_006B7E70), ... |
| `cmd_next_bun` | Goes on to the next clause: settles the current one (apiask_25_FirstKakutei writes the settled text into the keyboard's settled-text buffer, D_006B7E70), calls ... |
| `sk_zenkaku_ck` | Tells whether the keyboard's current board types full-width characters: the byte for the board in a table (nonzero is yes; it is the table's byte, not 0 or 1) |

### [symbol_cand_tables_f1.c](symbol_cand_tables_f1.c)

**File 1 only.**

### [symbol_cand_tables_f2.c](symbol_cand_tables_f2.c)

**File 2 only.**

Made by `tools/signs.py`.

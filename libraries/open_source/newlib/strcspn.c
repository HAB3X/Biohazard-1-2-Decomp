// cc: ee-gcc2.96 -O2 -G0 -g -fno-builtin
/* BOTH GAMES | libraries > open source > newlib > strcspn.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/newlib/strcspn.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

/* Counts how many characters at the start of a text are none of a given set (the C library's strcspn). In: `string`,
   the text; `reject`, the set. Out: the count, which is the place of the first character from the set, or the text's
   length when there is none.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/newlib/strcspn.c strcspn
unsigned int strcspn(const char *string, const char *reject) {
    const char *start = string;
    const char *candidate;

    while (*string) {
        for (candidate = reject; *candidate; candidate++) {
            if (*string == *candidate) {
                break;
            }
        }
        if (*candidate) {
            break;
        }
        string++;
    }
    return string - start;
}

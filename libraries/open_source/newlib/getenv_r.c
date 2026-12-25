// cc: ee-gcc2.96 -O2 -G0 -g -fno-builtin
/* BOTH GAMES | libraries > open source > newlib > getenv_r.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/newlib/getenv_r.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "libc/newlib_stdio.h"
#include "cri/string_2.h"
#include "libc/newlib_env.h"

#define ENV_LOCK __env_lock(reent_ptr)
#define ENV_UNLOCK __env_unlock(reent_ptr)
extern char ***p_environ;


/* Looks up a setting by name in the C library's list of settings (the environment: lines such as "HOME=/"). In:
   `name`, the setting's name; `offset`, where to put its place in the list. Out: the text after the "=", or 0 when
   the list has no such setting. _getenv_r below uses it.
   Name: newlib's own name, as Digimon World 4's decomp has it.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/newlib/getenv_r.c _findenv_r
char *
_findenv_r(struct _reent *reent_ptr, register const char *name, int *offset) {
  register int len;
  register char **p;
  const char *c;

  ENV_LOCK;

  /* No list at all (as on the PS2): no setting. This early return skips ENV_UNLOCK; that does no harm, because the
     lock does nothing on this system (__env_lock in libc.c). */
  if (!*p_environ)
    return NULL;

  /* Count the name's letters, up to its end or an "=". */
  c = name;
  len = 0;
  while (*c && *c != '=')
    {
      c++;
      len++;
    }

  /* Look at each line of the list: one that starts with the name and then "=" is the setting. */
  for (p = *p_environ; *p; ++p)
    if (!strncmp (*p, name, len))
      if (*(c = *p + len) == '=')
	{
	  *offset = p - *p_environ;
          ENV_UNLOCK;
	  return (char *) (++c);
	}
  ENV_UNLOCK;
  return NULL;
}


/* The worker behind getenv: looks up a named setting in the C library's list of settings. In: `reent_ptr`, the C
   library's working record (where it keeps its notes, such as the last error); `name`, the setting's name. Out: the
   text after the "=", or 0.
   Name: newlib's own name, as Digimon World 4's decomp has it. The online code's security library (SSL) asks for
   settings with getenv; on the PS2 the list is empty, so the answer is always 0.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/newlib/getenv_r.c _getenv_r
char *_getenv_r(struct _reent *reent_ptr, const char *name) {
    int offset;

    return _findenv_r(reent_ptr, name, &offset);
}

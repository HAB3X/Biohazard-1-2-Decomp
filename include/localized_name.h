/* BOTH GAMES | include > localized_name.h */
#ifndef LOCALIZED_NAME_H
#define LOCALIZED_NAME_H

/* A file's name as the build loads it: PAL File 2 adds the language chosen on the setup screen to it. */
#ifdef VERSION_F2_PAL
char *localize_file_name(char *name);
#define LOCALIZED(name) localize_file_name(name)
#else
#define LOCALIZED(name) (name)
#endif

#endif

/* BOTH GAMES | include > versions.h */
/* Made by tools/versions.py from config/versions.json (the releases and the names each one's build
   defines) and config/bytematch.json (the programs on each disc): change those and run the tool, not this
   header. docs/VERSIONS.md says how to use it. */
#ifndef VERSIONS_H
#define VERSIONS_H

/* Every release, numbered in order: File 1 before File 2; within a game Japan, the US revisions, then PAL. */
#define RELEASE_F1_JP 1
#define RELEASE_F1_US_V1_01 2
#define RELEASE_F1_US_V2_00 3
#define RELEASE_F1_PAL 4
#define RELEASE_F2_JP 5
#define RELEASE_F2_US 6
#define RELEASE_F2_PAL 7

/* RELEASE: the release this build is for, worked out from the names its build defines. A build that defines
   another mix of names stops here. */
#if defined(VERSION_F1) && !defined(VERSION_F1_US) && !defined(VERSION_F1_US_V1_01) && !defined(VERSION_F1_US_V2_00) \
    && !defined(VERSION_F1_PAL)
#define RELEASE RELEASE_F1_JP
#elif defined(VERSION_F1) && defined(VERSION_F1_US) && defined(VERSION_F1_US_V1_01) && !defined(VERSION_F1_US_V2_00) \
    && !defined(VERSION_F1_PAL)
#define RELEASE RELEASE_F1_US_V1_01
#elif defined(VERSION_F1) && defined(VERSION_F1_US) && !defined(VERSION_F1_US_V1_01) && defined(VERSION_F1_US_V2_00) \
    && !defined(VERSION_F1_PAL)
#define RELEASE RELEASE_F1_US_V2_00
#elif defined(VERSION_F1) && !defined(VERSION_F1_US) && !defined(VERSION_F1_US_V1_01) && !defined(VERSION_F1_US_V2_00) \
    && defined(VERSION_F1_PAL)
#define RELEASE RELEASE_F1_PAL
#elif defined(VERSION_F2) && !defined(VERSION_F2_US) && !defined(NETFRONT_REGIONAL) && !defined(VERSION_F2_PAL)
#define RELEASE RELEASE_F2_JP
#elif defined(VERSION_F2) && defined(VERSION_F2_US) && defined(NETFRONT_REGIONAL) && !defined(VERSION_F2_PAL)
#define RELEASE RELEASE_F2_US
#elif defined(VERSION_F2) && !defined(VERSION_F2_US) && defined(NETFRONT_REGIONAL) && defined(VERSION_F2_PAL)
#define RELEASE RELEASE_F2_PAL
#else
#error "versions.h: the build defines no release's names (config/versions.json)"
#endif

/* What differs between releases, each 1 or 0 for this build. Ask `#if REGION_PAL`, never `#ifdef`. */
/* A Japanese release (every revision). */
#define REGION_JP (RELEASE == RELEASE_F1_JP || RELEASE == RELEASE_F2_JP)
/* A US release (every revision). */
#define REGION_US (RELEASE == RELEASE_F1_US_V1_01 || RELEASE == RELEASE_F1_US_V2_00 || RELEASE == RELEASE_F2_US)
/* A PAL release (every revision). */
#define REGION_PAL (RELEASE == RELEASE_F1_PAL || RELEASE == RELEASE_F2_PAL)
/* The disc has the online programs (NETWK and the rest). */
#define HAS_ONLINE (RELEASE != RELEASE_F1_PAL)

/* REGION_CONST(jp, us, pal): one number that differs by region, as this build's region's value. */
#define REGION_CONST(jp, us, pal) (REGION_PAL ? (pal) : REGION_US ? (us) : (jp))

#endif

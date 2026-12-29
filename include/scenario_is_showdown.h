/* BOTH GAMES | include > scenario_is_showdown.h */
#ifndef SCENARIO_IS_SHOWDOWN_H
#define SCENARIO_IS_SHOWDOWN_H

#include "common.h"
#include "options.h"
#include "enums/scenario.h"

/* Whether this is one of the three Showdown scenarios.
   File 2 only. */
static inline s32 Scenario_IsShowdown(void) {
    return gOptions.scenario >= SCENARIO_SHOWDOWN_1 && gOptions.scenario <= SCENARIO_SHOWDOWN_3;
}

#endif

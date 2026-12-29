/* BOTH GAMES | include > weapon_hit_effects.h */
#ifndef WEAPON_HIT_EFFECTS_H
#define WEAPON_HIT_EFFECTS_H

/* The effects shown where a weapon hits, by effect number (Effect_SpawnWeaponHit). Each is named for the weapons whose
   row of the hit table (File 1 gWeaponHitEffects, File 2 gWeaponHitEffects, by WEAPON_KIND_*) gives it. Bullets give
   the others: 0x28, and 0x2B for the shotguns. */
enum WeaponHitEffect {
    WEAPON_HIT_NONE = -1,
    WEAPON_HIT_BLUNT = 0x2A,    /* pipe, timber, hammer, crutch (File 2); also the second part of the acid */
    WEAPON_HIT_AXE = 0x32,
    WEAPON_HIT_BURST = 0x46,    /* burst round, grey bottle */
    WEAPON_HIT_GAS = 0x49,      /* gas round */
    WEAPON_HIT_FLAME = 0x4B,    /* flame round, firebomb */
    WEAPON_HIT_ROCKET = 0x50,   /* rocket launcher */
    WEAPON_HIT_SOLVENT = 0x78,  /* solvent bottle (File 2) */
    WEAPON_HIT_ACID = 0x79      /* acid round, yellow bottle */
};

#endif

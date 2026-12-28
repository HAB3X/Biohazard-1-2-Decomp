/* BOTH GAMES | include > contact_effect.h */
#ifndef CONTACT_EFFECT_H
#define CONTACT_EFFECT_H

/* What shows where something is hit: the kinds Effect_SpawnContactByKind takes, and an actor's hitKind. Each is named
   for what that function starts; the kinds nobody has told apart yet keep their number. */
enum ContactEffect {
    CONTACT_WEAPON = 6,         /* the effect of the weapon that hit it (Effect_SpawnWeaponHit) */
    CONTACT_BLOOD_BURST = 7,    /* Effect_SpawnBurst72To75: a burst and a mark on the floor */
    CONTACT_PUFF = 8,           /* effect 0x73, a puff, at a random size */
    CONTACT_NONE = 9,           /* shows nothing by itself; enemies turn it into another */
    CONTACT_SPARKS = 10         /* the electric sparks of a stun weapon */
};

#endif

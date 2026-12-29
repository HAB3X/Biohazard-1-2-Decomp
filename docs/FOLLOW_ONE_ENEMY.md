# Follow one enemy

The giant moth of File 1, from room load to death. Other enemies work the same way.
`python3 -I tools/where.py NAME` finds any function named here.

| When | Function |
|---|---|
| The room loads | `Placement_CreateRoomEnemies` |
| Every frame | `Enemy_UpdateAll` calls `Moth_Update` |
| First frame | `Moth_Init` |
| Resting on a wall | `Moth_Idle` |
| The rest is over | `Moth_LeaveWall` |
| Flying | `Moth_FlyAndPerch`, `Moth_SwoopAcrossPit` |
| Next action | `Moth_ChooseAction` |
| Attack | `Moth_DiveAttack` |
| Hit | `Moth_TakeHit`, then `Moth_Hurt` |
| Death | `Moth_DieInAir`, then `Moth_Hide` |
| Drawing | `Enemy_DrawAll` |

## Room load

`Room_FinishLoading` calls `Placement_CreateRoomEnemies` in
[placement.c](../src/game/enemies/placement/placement.c). File 2's version is in
[placement_create_f2.c](../src/game/enemies/placement/placement_create_f2.c). For each row of `gEnemySets` that belongs
to the room:

1. `Enemy_Alloc` takes a free `Enemy` from the pool of 50 and adds it to `gEnemyList`.
2. `t->kind` is the enemy type. The moth is 9.
3. `t->update` is the type's function: `D_006D7040` turns the type into a row of `D_006D7110`. For the moth it is
   `Moth_Update`. Both tables are in [update_slots_f1.c](../src/game/enemies/placement/update_slots_f1.c).
4. `Enemy_SetUpFromSet` copies the health, position and behaviour numbers.

## Every frame

`Game_UpdateFrame` in [game_phase_playing.c](../src/game/game_flow/room_change/game_phase_playing.c) runs the room
script, the players, the NPCs, the enemies (`Enemy_UpdateAll`), then the camera and the rest.

The rest is in [moth_f1.c](../src/game/enemies/giant_moth/moth_f1.c). `Moth_Update` saves the last position, answers a
hit, runs the current action, moves the moth and keeps it out of walls.

| Member | Contents |
|---|---|
| `t->act[0]` | action: 0 set up, 1 moving, 2 attacking, 3 hurt, 4 gone |
| `t->act[1]` | step of the action |
| `t->act[2]` | place in the step |
| `t->act[3]` | reset to 0 with the others; the moth doesn't use it |
| `t->posture` | 0 on a wall, 1 in the air |

`D_006D8B60[t->act[0]](t)` calls the action's function, and that calls the step's. The tables are in
[step_tables_f1.c](../src/game/enemies/giant_moth/step_tables_f1.c).

## Moving and attacking

- `Moth_Init` looks for a wall ahead and puts the moth on it. If the enemy set says it is dead, it goes to action 4.
- `Moth_Idle` rests for a random number of rounds of its animation, then starts `Moth_LeaveWall`.
- `Moth_LeaveWall` drops off sideways, turns around and sets `posture` to 1.
- `Moth_FlyAndPerch` flies until it finds a wall to land on or its timer runs out. Then `Moth_ChooseAction` picks: fly
  on, swoop across the pit, or dive at a target with an interest of 250 or more. It leaves alone a target that is
  already down.

## Hit and death

1. A hit sets `t->unk13F`. On its next update the moth calls `Moth_TakeHit`, which takes off the damage.
2. If it lives, `Moth_ChooseHurtStep` picks a flinch: steps 0 to 2 on the wall, 3 to 5 in the air.
3. If it dies, `Moth_ChooseDeathStep` picks step 7 on the wall or 6 in the air. `Moth_DieOnWall` lets go and continues
   with step 6, `Moth_DieInAir`.
4. `Moth_Hide` (action 4) hides it.

`Enemy_DrawAll` in [placement_draw_f1.c](../src/game/enemies/placement/placement_draw_f1.c) draws every enemy that is
active, visible and not right up against the camera.

Other enemies: [enemies/README.md](enemies/README.md).

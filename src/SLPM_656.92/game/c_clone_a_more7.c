#include "common.h"
#include "object.h"
#include "game.h"
#include "zonerec.h"
#include "item.h"
#include "effect.h"

void publish_actor_pending_interaction_code_candidate(void *o, u8 code);
void initialize_actor_request_task(u8 *a, void *b);

/* Sets up a request task for an actor and tells the other actor to wait for an interaction (code 5). */
void initialize_actor_request_task(u8 *a, void *b) {
    a[4] = 1;
    a[5] = 0;
    a[6] = 0;
    a[7] = 0;
    a[8] = 0;
    a[3] = 5;
    publish_actor_pending_interaction_code_candidate(b, 5);
}

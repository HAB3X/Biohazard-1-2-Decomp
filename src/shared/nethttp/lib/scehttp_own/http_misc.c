// cc: ee-gcc2.9-991111 -O2 -G0
/* Sony's HTTP library (libhttp, as linked into NETHTTP.BIN): small functions. Names from the game's symbol
   lists (MH1's symbols); the layouts below are only what these functions read. */

int cleanup_response(void *client, int a);
int ReleaseTimerAlarm(int id);
int DeleteSema(int sema);
void lock_terminate(void);
extern int date_timer;
extern int memlock;

typedef struct {
    unsigned char unk0[0x24];
    int socket_error;           /* 0x24 */
    int resolve_error;          /* 0x28 */
} sceHTTPConn;

int sceHTTPCleanUpResponse(void *client) {
    return cleanup_response(client, 1);
}

int sceHTTPGetSocketError(sceHTTPConn *c) {
    if (c == 0) {
        return -1;
    }
    return c->socket_error;
}

int sceHTTPGetResolveError(sceHTTPConn *c) {
    if (c == 0) {
        return -1;
    }
    return c->resolve_error;
}

void sceHTTPLibReleaseDateTimer(void) {
    if (date_timer != -1) {
        ReleaseTimerAlarm(date_timer);
    }
}

int lmalloc_terminate(void) {
    lock_terminate();
    return 0;
}

void lock_terminate(void) {
    if (memlock != -1) {
        DeleteSema(memlock);
    }
}

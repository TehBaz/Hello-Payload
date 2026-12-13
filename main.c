/*
 * hello_notify - minimal PS5 test payload.
 * Shows an on-screen notification: "Hello - AmiRAli", then exits.
 *
 * Build with ps5-payload-sdk (see README.md) and send the ELF to elfldr (port 9021).
 */

#include <stdio.h>
#include <string.h>
#include <unistd.h>

#define NOTIFY_TEXT "Hello - AmiRAli"

/* Layout used by sceKernelSendNotificationRequest (same declaration style as klogsrv). */
typedef struct notify_request {
  char useless1[45];
  char message[3075];
} notify_request_t;

int sceKernelSendNotificationRequest(int, notify_request_t*, size_t, int);

static void
notify(const char* text) {
  notify_request_t req;

  memset(&req, 0, sizeof(req));
  strncpy(req.message, text, sizeof(req.message) - 1);

  sceKernelSendNotificationRequest(0, &req, sizeof(req), 0);
}

int
main(void) {
  /* stdout goes to the loader's socket (e.g. `socat - tcp:PS5:9021` style setups) */
  puts("hello_notify: sending notification...");

  notify(NOTIFY_TEXT);

  puts("hello_notify: done");
  return 0;
}

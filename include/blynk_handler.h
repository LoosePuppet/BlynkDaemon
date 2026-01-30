#ifndef __EXECUTION__
#define __EXECUTION__

#include <signal.h>
#include <mosquitto.h>

int blynk_connect(const struct arguments arguments, struct mosquitto *client);
void running(struct mosquitto *client, const char *devID);
#endif
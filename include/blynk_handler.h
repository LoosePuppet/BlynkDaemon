#ifndef __EXECUTION__
#define __EXECUTION__

#include <signal.h>
#include <mosquitto.h>
#include "blynkmqtt.h"

int blynk_start(const struct arguments arguments, struct blynk_mqtt *blynk);
void running(struct blynk_mqtt *blynk, const char *devID);
#endif
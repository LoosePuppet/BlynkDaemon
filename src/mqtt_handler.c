#include <syslog.h>
#include <mosquitto.h>
#include <string.h>
#include <stdio.h>
#include "blynkmqtt.h"

void on_connnected(struct blynk_mqtt *blynk, void *obj, int rc)
{
    syslog(LOG_INFO, "Connected to Tuya");
}

void on_disconnect(struct blynk_mqtt *blynk, void *obj, int rc)
{
    syslog(LOG_INFO, "Disconected from Tuya");
}

void on_messages(struct blynk_mqtt *blynk, void *obj, const struct blynk_msg *msg)
{
    syslog(LOG_INFO, "Received data from Tuya Cloud");
}

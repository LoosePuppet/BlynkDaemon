#ifndef _MQTT_HANDLER_
#define _MQTT_HANDLER_

#include <mosquitto.h>
#include "blynkmqtt.h"
/*
void on_connnected(struct mosquitto *mosq, void *obj, int rc);
void on_disconnect(struct mosquitto *mosq, void *obj, int rc);
void on_messages(struct mosquitto *mosq, void *obj, const struct mosquitto_message *msg);
*/
void on_connnected(struct blynk_mqtt *blynk, void *obj, int rc);
void on_disconnect(struct blynk_mqtt *blynk, void *obj, int rc);
void on_messages(struct blynk_mqtt *blynk, void *obj, const struct blynk_msg *msg);
#endif
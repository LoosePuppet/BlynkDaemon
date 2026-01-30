#ifndef _MQTT_HANDLER_
#define _MQTT_HANDLER_

#include <mosquitto.h>

void on_connnected(struct mosquitto *mosq, void *obj, int rc);
void on_disconnect(struct mosquitto *mosq, void *obj, int rc);
void on_messages(struct mosquitto *mosq, void *obj, const struct mosquitto_message *msg);
void message_callback(struct mosquitto *mosq, void *obj, const struct mosquitto_message *msg);
#endif
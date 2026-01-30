#include <syslog.h>
#include <mosquitto.h>
#include <string.h>
#include <stdio.h>

void on_connnected(struct mosquitto *mosq, void *obj, int rc)
{
    syslog(LOG_INFO, "Connected to Tuya");
}

void on_disconnect(struct mosquitto *mosq, void *obj, int rc)
{
    syslog(LOG_INFO, "Disconected from Tuya");
}

void on_messages(struct mosquitto *mosq, void *obj, const struct mosquitto_message *msg)
{
    syslog(LOG_INFO, "Received data from Tuya Cloud");
}

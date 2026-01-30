#include <syslog.h>
#include <mosquitto.h>
#include <stdio.h>

void on_connnected(struct mosquitto *mosq, void *obj, int rc)
{
    if(rc != 0){
        mosquitto_disconnect(mosq);
    }
    syslog(LOG_INFO, "Connected to Blynk");
}

void on_disconnect(struct mosquitto *mosq, void *obj, int rc)
{
    syslog(LOG_INFO, "Disconected from Blynk");
}

void on_messages(struct mosquitto *mosq, void *obj, const struct mosquitto_message *msg)
{
    syslog(LOG_INFO, "Received data from Blynk Cloud");
}

void on_pubblish(struct mosquitto *mosq, void *obj, int md)
{
    printf("Published message\n");
}
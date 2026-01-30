#include <syslog.h>
#include <mosquitto.h>
#include <string.h>
#include <stdio.h>

void on_connnected(struct mosquitto *mosq, void *obj, int rc)
{
    printf("Connected. reason code: %s\n", mosquitto_connack_string(rc));
    syslog(LOG_INFO, "Connected to Tuya");
}

void on_disconnect(struct mosquitto *mosq, void *obj, int rc)
{
    printf("Disconnected\n");
    syslog(LOG_INFO, "Disconected from Tuya");
}

void on_messages(struct mosquitto *mosq, void *obj, const struct mosquitto_message *msg)
{
    printf("Got message\n");
    syslog(LOG_INFO, "Received data from Tuya Cloud");
    printf("Got %s, value: %.*s\n",
           msg->topic,
           msg->payloadlen, (char*)msg->payload);

    if (0 == strcmp(msg->topic, "downlink/ds/terminal")) {
        char buff[128];
        int len = snprintf(buff, sizeof(buff),
                           "Your command: %.*s",
                           msg->payloadlen, (char*)msg->payload);
        mosquitto_publish(mosq, NULL, "ds/terminal", len, buff, 0, false);
    }
    /*switch (msg->type)
    {
    case THING_TYPE_ACTION_EXECUTE:
        action_selection(msg);
        break;
    
    default:
        break;
    }*/
}

void message_callback(struct mosquitto *mosq, void *obj, const struct mosquitto_message *msg)
{
    printf("Got %s, value: %.*s\n",
           msg->topic,
           msg->payloadlen, (char*)msg->payload);

    if (0 == strcmp(msg->topic, "downlink/ds/terminal")) {
        char buff[128];
        int len = snprintf(buff, sizeof(buff),
                           "Your command: %.*s",
                           msg->payloadlen, (char*)msg->payload);
        mosquitto_publish(mosq, NULL, "ds/terminal", len, buff, 0, false);
    }
}

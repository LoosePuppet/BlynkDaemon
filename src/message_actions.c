#include <syslog.h>
#include <stdio.h>
#include <string.h>
#include "message_actions.h"
//#include <cjson/cJSON.h>

/*
typedef void (* FunctionPointer)(const tuyalink_message_t *msg);

enum Action{
    create_file,
};

void action_create_file(const tuyalink_message_t *msg)
{
    const cJSON *inputParams = NULL;
    const cJSON *input = NULL;
    cJSON *data = cJSON_Parse(msg->data_string);

    inputParams = cJSON_GetObjectItemCaseSensitive(data, "inputParams");
    input = cJSON_GetObjectItemCaseSensitive(inputParams, "input");

    FILE *fp = NULL;
    syslog(LOG_INFO, "Accessing file /tmp/tuya_action.log");
    fp = fopen("/tmp/tuya_action.log", "a");
    syslog(LOG_INFO, "Writing to tuya_action.log");
    fprintf(fp, "%s\n", input->valuestring);

    cJSON_Delete(data);
    fclose(fp);

}

static FunctionPointer actions[] = 
{
    action_create_file,
};

void action_selection(const tuyalink_message_t *msg)
{
    
    cJSON *data = cJSON_Parse(msg->data_string);
    if(data == NULL){
        syslog(LOG_ERR, "Failed to read JSON data");
        goto end;

    }
    const cJSON *type = NULL;
    type = cJSON_GetObjectItemCaseSensitive(data, "action");
    char *check = type->valuestring;
    if (strcmp(check, "act") == 0) {
        actions[create_file](msg);
    }
end:
    cJSON_Delete(data);
}
*/
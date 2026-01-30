#include <stdio.h>
#include <stdlib.h>
#include <sys/sysinfo.h>
#include <string.h>

#include "data_collection.h"
#include "data_formating.h"

void format_ulong(char out[], char *type, unsigned long data)
{
    sprintf(out, "{\"%s\":\"%lu\"}", type, data);
}

void format_long_double(char out[], char *type, long double data)
{
    sprintf(out, "{\"%s\":\"%Lf\"}", type, data);
}

void interface_format(char **out, struct interface_info **list)
{
    struct interface_info *tmp = *list;
    while(tmp != NULL){
        long size = strlen(tmp->name) + strlen(tmp->addr) + strlen(tmp->netmask) + 50;
        if(*out == NULL){
            *out = (char *)malloc(size+1);
            *out[0] = '\0';
        } else {
            *out = (char *)realloc(*out, strlen(*out)+size+1);
            strcat(*out, ",");
        }
        char *line = (char *)malloc(size+1);
        line[0] = '\0';
        sprintf(line, "{%s (%s:%s)  %u  %u}", tmp->name, tmp->addr, tmp->netmask, tmp->rx_bytes, tmp->tx_bytes);
        strcat(*out, line);
        free(line);
        tmp = tmp->next;
    }
}

void interface_send_format(char **out, char *type, struct interface_info *list)
{
    char *data = NULL;
    interface_format(&data, &list);
    *out = (char *)malloc(strlen(data)+strlen(type)+13);
    sprintf(*out, "{\"%s\":[%s]}", type, data);
    free(data);
}
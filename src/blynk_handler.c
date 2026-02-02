#include <string.h>
#include <syslog.h>
#include <unistd.h>
#include <stdlib.h>

#include <mosquitto.h>

#include "argument_handler.h"
#include "mqtt_handler.h"
#include "data_collection.h"
#include "data_formating.h"
#include "blynk_handler.h"

#include "blynkmqtt.h"


extern volatile sig_atomic_t run;

int blynk_start(const struct arguments arguments, struct blynk_mqtt *blynk)
{
    int argDevID = strcmp(arguments.template_id, "-");
    int argDevS = strcmp(arguments.auth_token, "-");
    int prodID = strcmp(arguments.template_name, "-");
    if(argDevID == 0 || argDevS == 0 || prodID == 0){
        syslog(LOG_WARNING, "Not enough parameters to start connecting");
        return -1;
    }
    int ret;
    blynk_conn_cb_set(blynk, on_connnected);
    blynk_dc_cb_set(blynk, on_disconnect);
    blynk_msg_cb_set(blynk, on_messages);
    blynk_connect(blynk, arguments.auth_token);
    /*mosquitto_connect_callback_set(client, on_connnected);
    mosquitto_disconnect_callback_set(client, on_disconnect);
    mosquitto_message_callback_set(client, on_message);

    mosquitto_username_pw_set(client, "device", arguments.auth_token);

    mosquitto_connect_async(client, "blynk.cloud", 1883, 45);*/

    return 0;
}

void running(struct blynk_mqtt *blynk, const char *devID)
{
    int ret = 0;
    long double cpu;
    char tot_ram[40];
    char f_ram[40];
    char uptime[40];
    char cpuC[50];
    while (run) {
        cpu = 0;
        tot_ram[0] = '\0';
        f_ram[0] = '\0';
        uptime[0] = '\0';
        cpuC[0] = '\0';
        //mosquitto_loop(client, -1, 1);
        long prevIdle;
        long prevTotal = get_cpu_total(&prevIdle);
        sleep(3);

        //Handling memory information sending
        //syslog(LOG_INFO, "Getting system memory and uptime");
        //printf("Memory and uptime report:\n");
        struct sysinfo info;
        ret = memory_report_handler(info);
        if(ret == 0){
            /*format_ulong(tot_ram, "t_ram", info.totalram);
            format_ulong(f_ram, "f_ram", info.freeram);
            format_ulong(uptime, "uptime", info.uptime);*/
            int len1 = snprintf(tot_ram, sizeof(tot_ram), "%lu", info.totalram);
            int len2 = snprintf(f_ram, sizeof(f_ram), "%lu", info.freeram);
            int len3 = snprintf(uptime, sizeof(uptime), "%lu", info.uptime);
            //printf("Total ram: %s\n", tot_ram);
            blynk_send(blynk, "ds/TotalRam", len1, tot_ram);
            blynk_send(blynk, "ds/FreeRam", len2, f_ram);
            blynk_send(blynk, "ds/Uptime", len3, uptime);
            /*mosquitto_publish(client, NULL, "ds/TotalRam", len1, tot_ram, 0, false);
            mosquitto_publish(client, NULL, "ds/FreeRam", len2, f_ram, 0, false);
            mosquitto_publish(client, NULL, "ds/Uptime", len3, uptime, 0, false);*/
            /*tuyalink_thing_property_report(client, devID, tot_ram);
            tuyalink_thing_property_report(client, devID, f_ram);
            tuyalink_thing_property_report(client, devID, uptime);*/
        }

        /*struct interface_info *interfaces = NULL;
        ret = network_report_handler(&interfaces);
        if(ret == 0 && interfaces != NULL){
            char *inter_info = NULL;
            interface_send_format(&inter_info, "interfaces", interfaces);
            printf("%s\n", inter_info);
            tuyalink_thing_property_report(client, devID, inter_info);
            free(inter_info);
        }
        free_interface_info(&interfaces);*/

        if(prevTotal > -1){
            //syslog(LOG_INFO, "Getting CPU usage");
            cpu = cpu_usage_handler(prevTotal, prevIdle);
            if(cpu > -1){
                //syslog(LOG_INFO, "Sending CPU usage");
                //format_long_double(cpuC, "cpu", cpu);
                int len = snprintf(cpuC, sizeof(cpuC), "%Lf", cpu);
                blynk_send(blynk, "ds/CPU", len, cpuC);
                //mosquitto_publish(client, NULL, "ds/CPU", len, cpuC, 0, false);
                //tuyalink_thing_property_report(client, devID, cpuC);
            }
        }

    }
}

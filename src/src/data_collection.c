#include <stdio.h>
#include <stdlib.h>
#include <syslog.h>
#include <sys/types.h>
#include <ifaddrs.h>
#include <time.h>
#include <sys/time.h>
#include "data_collection.h"
#include "interface_handler.h"


int memory_report_handler(struct sysinfo info)
{
    int ret;
    ret = sysinfo(&info);
    if (ret != 0) {
        syslog(LOG_ERR, "Failed to get system memory and uptime information");
        return ret;
    }
    
    return 0;
}


int network_report_handler(struct interface_info **list)
{
    struct ifaddrs *ifaddrs;
    int ret;
    ret = getifaddrs(&ifaddrs);
    if(ret == -1){
        syslog(LOG_ERR, "Failed to get network interface information");
        return -1;
    }

    struct packet_sock_info *packs = NULL;
    struct inet_info *net = NULL;

    get_interface_structs(ifaddrs, &packs, &net);

    struct packet_sock_info *tmp_pack = packs->next;
    struct inet_info *tmp_net = net->next;

    *list = get_interfaces(tmp_pack, tmp_net);

    freeifaddrs(ifaddrs);
    free_inet_info(&net);
    free_pack_info(&packs);
    return 0;
}

void free_interface_info(struct interface_info **list)
{
    struct interface_info *toDelete = *list;
    while(*list != NULL){
        *list = (*(list))->next;
        free(toDelete->name);
        free(toDelete);
        toDelete = *list;
    }

}

long double cpu_usage_handler(long prevTotal, long prevIdle)
{
    long cIdle;
    long cTotal = get_cpu_total(&cIdle);
    long total = cTotal - prevTotal;
    long idle = cIdle - prevIdle;
    long double cpuUsage = ((long double)total - (long double)idle) / (long double)total;
    cpuUsage *= 100;
    return cpuUsage;
}

long get_cpu_total(long *idle)
{
    FILE *fp;
    fp = fopen("/proc/stat", "r");
    if(fp == NULL){
        syslog(LOG_ERR, "Failed to read /proc/stat");
        return -1;
    }
    long int times[10];
    char name[10];
    fscanf(fp, "%s %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld", name, &times[0], &times[1], &times[2], &times[3], &times[4], 
        &times[5], &times[6], &times[7], &times[8], &times[9]);
    long total = times[0] + times[1] + times[2] + times[3] + times[4] + times[5] + times[6] + times[7];
    *idle = times[3] + times[4];
    fclose(fp);
    return total;
}
#ifndef __DATA_COLLECTION__
#define __DATA_COLLECTION__

#include <sys/sysinfo.h>
#include <netdb.h>

struct packet_sock_info {
    char *name;
    unsigned int rx_bytes;
    unsigned int tx_bytes;
    struct packet_sock_info *next;
};

struct inet_info {
    char *name;
    char addr[NI_MAXHOST];
    char netmask[NI_MAXHOST];
    struct inet_info *next;
};

struct interface_info {
    char *name;
    char addr[NI_MAXHOST];
    char netmask[NI_MAXHOST];
    unsigned int rx_bytes;
    unsigned int tx_bytes;
    struct interface_info *next;
};

/**
 * Gets total and free memory alongside system uptime information.
 * Information is copied and formated to the arrays provided to the function.
 */
int memory_report_handler(struct sysinfo info);
/**
 * Gets the list of network interfaces and provides their name, address, netmask, received bytes, transmited bytes
 */
int network_report_handler(struct interface_info **list);
/**
 * Calculates CPU usage % by using old CPU total and idle times and outputs rezult to cpu[].
 */
long double cpu_usage_handler(long prevTotal, long prevIdle);
/**
 * Provides CPU total time by reading /proc/stat
 * Outputs total idle time through parameter idle
 */
long get_cpu_total(long *idle);

void free_interface_info(struct interface_info **list);

#endif
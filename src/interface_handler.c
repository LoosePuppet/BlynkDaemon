#include <stdio.h>
#include <stdlib.h>
#include <ifaddrs.h>
#include <linux/if_link.h>
#include <string.h>
#include <sys/socket.h>
#include "interface_handler.h"

struct interface_info *get_interfaces(struct packet_sock_info *pack, struct inet_info *net)
{
    struct interface_info *interfaces = NULL;
    while (pack != NULL && net != NULL) {
        if(strcmp(pack->name,net->name) == 0){
            struct interface_info *node = create_interface_node(pack, net);
            add_interface_info(node, &interfaces);
            net = net->next;
        }
        pack = pack->next;
    }
    return interfaces;
}

void get_interface_structs(struct ifaddrs *ifaddrs, struct packet_sock_info **pack_list, struct inet_info **inet_list)
{
    struct ifaddrs *tmp = NULL;

    for(tmp = ifaddrs; tmp != NULL; tmp = tmp->ifa_next){
        int family = tmp->ifa_addr->sa_family;
        if(family == AF_PACKET){
            struct packet_sock_info *node = create_pack_node(tmp);
            network_packet_info(node, pack_list);
        } else if (family == AF_INET) {
            struct inet_info *node = create_inet_node(tmp);
            network_inet_info(node, inet_list);
        }
    }

}

void free_pack_info(struct packet_sock_info **list)
{
    struct packet_sock_info *toDelete = *list;
    while(*list != NULL){
        *list = (*(list))->next;
        free(toDelete);
        toDelete = *list;
    }
}

void free_inet_info(struct inet_info **list)
{
    struct inet_info *toDelete = *list;
    while(*list != NULL){
        *list = (*(list))->next;
        free(toDelete);
        toDelete = *list;
    }
}

void add_interface_info(struct interface_info *node, struct interface_info **list)
{

    struct interface_info *tmp = *list;
    if(tmp == NULL){
        *list = node;
        return;
    }

    while (tmp->next != NULL)
        tmp = tmp->next;
    
    tmp->next = node;
}

struct interface_info *create_interface_node(struct packet_sock_info *pack, struct inet_info *net)
{
    struct interface_info *node = (struct interface_info *)malloc(sizeof(struct interface_info));
    node->next = NULL;
    node->name = (char *)malloc(strlen(net->name)+1);
    strcpy(node->name, net->name);
    strcpy(node->addr, net->addr);
    strcpy(node->netmask, net->netmask);
    node->rx_bytes = pack->rx_bytes;
    node->tx_bytes = pack->tx_bytes;

    return node;
}

struct packet_sock_info *create_pack_node(struct ifaddrs *ifaddrs)
{
    struct packet_sock_info *arrow = (struct packet_sock_info *)malloc(sizeof(struct packet_sock_info));
    arrow->name = ifaddrs->ifa_name;
    struct rtnl_link_stats *stats = ifaddrs->ifa_data;
    arrow->rx_bytes = stats->rx_bytes;
    arrow->tx_bytes = stats->tx_bytes;
    arrow->next = NULL;

    return arrow;
}

void network_packet_info(struct packet_sock_info *node, struct packet_sock_info **list)
{
    struct packet_sock_info *tmp = *list;
    if(tmp == NULL) {
        *list = node;
        return;
    }

    while(tmp->next != NULL)
        tmp = tmp->next;
    
    tmp->next = node;
}

struct inet_info *create_inet_node(struct ifaddrs *ifaddrs)
{
    struct inet_info *arrow = (struct inet_info *)malloc(sizeof(struct inet_info));
    arrow->name = ifaddrs->ifa_name;
    arrow->next = NULL;
    getnameinfo(ifaddrs->ifa_addr, sizeof(struct sockaddr_in), arrow->addr, NI_MAXHOST, NULL, 0, NI_NUMERICHOST);
    getnameinfo(ifaddrs->ifa_netmask, sizeof(struct sockaddr_in), arrow->netmask, NI_MAXHOST, NULL, 0, NI_NUMERICHOST);

    return arrow;
}

void network_inet_info(struct inet_info *node, struct inet_info **list)
{
    struct inet_info *tmp = *list;
    if(tmp == NULL) {
        *list = node;
        return;
    }

    while(tmp->next != NULL)
        tmp = tmp->next;
    
    tmp->next = node;
}
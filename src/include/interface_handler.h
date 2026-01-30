#ifndef __NETWORK_HANDLER__
#define __NETWORK_HANDLER__

#include "data_collection.h"

void network_packet_info(struct packet_sock_info *node, struct packet_sock_info **list);
void network_inet_info(struct inet_info *node, struct inet_info **list);
void add_interface_info(struct interface_info *node, struct interface_info **list);
struct interface_info *create_interface_node(struct packet_sock_info *pack, struct inet_info *net);
struct packet_sock_info *create_pack_node(struct ifaddrs *ifaddrs);
struct inet_info *create_inet_node(struct ifaddrs *ifaddrs);
void get_interface_structs(struct ifaddrs *ifaddrs, struct packet_sock_info **pack_list, struct inet_info **inet_list);
struct interface_info *get_interfaces(struct packet_sock_info *pack, struct inet_info *net);
void free_pack_info(struct packet_sock_info **list);
void free_inet_info(struct inet_info **list);

#endif
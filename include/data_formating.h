#ifndef __DATA_FORMATING__
#define __DATA_FORMATING__

#include "data_collection.h"

void format_ulong(char *out, char *type, unsigned long data);
void format_long_double(char *out, char *type, long double data);
void interface_send_format(char **out, char *type, struct interface_info *list);
#endif
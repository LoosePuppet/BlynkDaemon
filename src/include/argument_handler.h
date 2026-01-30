#ifndef _ARGUMENT_HANDLER_
#define _ARGUMENT_HANDLER_

#include <argp.h>

/**
 * arguments values:
 * 0 - Device ID
 * 1 - Device secret
 * 2 - Product ID
 */
struct arguments
{
  char *template_id;
  char *auth_token;
  char *template_name;
  int daemon;
};

error_t parse_opt(int key, char *arg, struct argp_state *state);
#endif
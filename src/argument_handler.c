#include "argument_handler.h"

error_t parse_opt(int key, char *arg, struct argp_state *state)
{
    struct arguments *arguments = state->input;

    switch (key)
    {
    case 'd':
        arguments->daemon = 1;
        break;
    case 'i':
        arguments->template_id = arg;
        break;
    case 's':
        arguments->auth_token = arg;
        break;
    case 'p':
        arguments->template_name = arg;
        break;
    /*case ARGP_KEY_ARG:
        if(state->arg_num >= 3)
            argp_usage(state);

        break;
    case ARGP_KEY_END:
        if (state->arg_num < 3)
            argp_usage(state);
        break;*/
    default:
        return ARGP_ERR_UNKNOWN;
    }
    return 0;
}
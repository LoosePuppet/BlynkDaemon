#include <stdlib.h>
#include <assert.h>
#include <stdio.h>
#include <unistd.h>
#include <syslog.h>
#include <signal.h>

#include <mosquitto.h>

#include "blynkmqtt.h"

#include "become_daemon.h"
#include "argument_handler.h"
#include "blynk_handler.h"

const char *argp_program_version = "argp-ex2 1.0";
const char *argp_program_bug_address = "<bug-gnu-utils@gnu.org>";
static char doc[] = "Daemon_argument_handler";
static char args_doc[] = "TemplateID AuthToken Template_Name";

static struct argp_option options[] = {
    {"daemon", 'd', 0, 0, "Turns the program into a daemon" },
    {"template-id", 'i', "TemplateID", 0, "Blynk Template ID"},
    {"secret", 's', "AuthToken", 0, "Device auth token to connect to Blynk"},
    {"template-name", 'p', "TemplateName", 0, "Template Name"},
    { 0 }
};

volatile sig_atomic_t run = 1;

static struct argp argp = { options, parse_opt, args_doc, doc };

void sig_handler(int signum)
{
    printf("\nSignal caught\n");
    syslog(LOG_WARNING, "Signal caught");
    run = 0;
}

int main(int argc, char **argv)
{
    signal(SIGINT, sig_handler);
    signal(SIGTERM, sig_handler);
    signal(SIGSTOP, sig_handler);
    int ret;
    const char *LOGNAME = "Blynkd";
    struct arguments arguments;
    arguments.daemon = 0;
    arguments.template_id = "-";
    arguments.auth_token = "-";
    arguments.template_name = "-";

    argp_parse(&argp, argc, argv, 0, 0, &arguments);

    openlog(LOGNAME, LOG_PID, LOG_USER);
    syslog(LOG_INFO, "Starting program");

    if (arguments.daemon == 1) {
        ret = become_daemon(0);
        if (ret) {
            syslog(LOG_USER | LOG_ERR, "error starting");
            closelog();
            return EXIT_FAILURE;
        }
        syslog(LOG_INFO, "Started as a daemon");
    }
    struct blynk_mqtt *blynk = (struct blynk_mqtt *)malloc(sizeof(struct blynk_mqtt));
    blynk_init(blynk);
    blynk_start(arguments, blynk);
    running(blynk, arguments.template_name);
    /*struct mosquitto *mosq;

    mosquitto_lib_init();

    mosq = mosquitto_new(NULL, true, 0);

    if (mosq){
        ret = blynk_connect(arguments, mosq);
        mosquitto_loop_start(mosq);
        if(ret == 0)
            running(mosq, arguments.template_name);
    }


    syslog(LOG_INFO, "Exiting program");
    if(ret == 0){
        mosquitto_disconnect(mosq);
        mosquitto_loop_stop(mosq, false);
    }
    mosquitto_destroy(mosq);
    mosquitto_lib_cleanup();*/
    blynk_cleanup(blynk);
    free(blynk);
    syslog(LOG_INFO, "Exiting program");
    closelog();
    /*free(arguments.device_id);
    free(arguments.device_secret);
    free(arguments.product_id);*/
    return 0;
}

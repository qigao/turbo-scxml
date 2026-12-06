#ifndef SCXML_CHTTP_APP_H
#define SCXML_CHTTP_APP_H

#include <chttp_app/application.h>

/* Per-Application Bean: the caller owns user through App close; the
 * Configurator owns this small receiver object. It is never a global route. */
typedef struct scxml_chttp_app_receiver {
    int initialized;
    void *user;
} scxml_chttp_app_receiver;

typedef struct scxml_chttp_app {
    chttp_application application;
    salts_configurator_provider_binding provider;
    salts_configurator_deployment deployment;
    chttp_controller controller;
} scxml_chttp_app;

/* The owner and action metadata/path storage must remain address-stable until
 * application.impl is NULL. A failed init may retain the App for explicit close. */
int scxml_chttp_app_init(scxml_chttp_app *owner,
    const chttp_server_config *http, const chttp_worker_config *workers,
    void *user, const chttp_action *actions, size_t action_count);

#endif

#ifndef {{ cookiecutter.library_name | replace('-', '_') | upper }}_H
#define {{ cookiecutter.library_name | replace('-', '_') | upper }}_H

#include "{{ cookiecutter.library_name | replace('-', '_') }}/config.h"

#include <stdalign.h>
#include <stdatomic.h>
#include <stdint.h>

typedef enum {
    {{ cookiecutter.library_name | replace('-', '_') | upper }}_OK = 0,
    {{ cookiecutter.library_name | replace('-', '_') | upper }}_ERR_ARG = 1,
    {{ cookiecutter.library_name | replace('-', '_') | upper }}_ERR_STATE = 2,
    {{ cookiecutter.library_name | replace('-', '_') | upper }}_ERR_PORT = 3,
    {{ cookiecutter.library_name | replace('-', '_') | upper }}_ERR_TIMEOUT = 4,
    {{ cookiecutter.library_name | replace('-', '_') | upper }}_ERR_FULL = 5
} {{ cookiecutter.library_name | replace('-', '_') }}_err_t;

typedef struct {
    const char *device_id;
    uint32_t credential_ref;
} {{ cookiecutter.library_name | replace('-', '_') }}_config_t;

typedef struct {
    uint32_t init_failures;
    uint32_t starts;
    uint32_t stops;
    uint32_t queue_drops;
    uint32_t port_failures;
} {{ cookiecutter.library_name | replace('-', '_') }}_diag_t;

typedef struct {
    uint8_t inited;
    uint8_t started;
    atomic_uint_least32_t stop_req;
    uint32_t credential_ref;
    {{ cookiecutter.library_name | replace('-', '_') }}_diag_t diag;
    uint8_t pool[{{ cookiecutter.library_name | replace('-', '_') | upper }}_POOL_BYTES];
    _Alignas(16) uint8_t port_mem[{{ cookiecutter.library_name | replace('-', '_') | upper }}_PORT_BYTES];
    uint32_t queue_buf[{{ cookiecutter.library_name | replace('-', '_') | upper }}_QUEUE_DEPTH];
    uint32_t queue_head;
    uint32_t queue_tail;
    uint32_t queue_count;
    void *ext_arg;
    {{ cookiecutter.library_name | replace('-', '_') }}_err_t (*ext_fn)(void *arg);
} {{ cookiecutter.library_name | replace('-', '_') }}_ctx_t;

{{ cookiecutter.library_name | replace('-', '_') }}_err_t {{ cookiecutter.library_name | replace('-', '_') }}_init({{ cookiecutter.library_name | replace('-', '_') }}_ctx_t *ctx, const {{ cookiecutter.library_name | replace('-', '_') }}_config_t *cfg);

{{ cookiecutter.library_name | replace('-', '_') }}_err_t {{ cookiecutter.library_name | replace('-', '_') }}_start({{ cookiecutter.library_name | replace('-', '_') }}_ctx_t *ctx);

{{ cookiecutter.library_name | replace('-', '_') }}_err_t {{ cookiecutter.library_name | replace('-', '_') }}_stop({{ cookiecutter.library_name | replace('-', '_') }}_ctx_t *ctx, uint32_t budget_ms);

{{ cookiecutter.library_name | replace('-', '_') }}_err_t {{ cookiecutter.library_name | replace('-', '_') }}_queue_put({{ cookiecutter.library_name | replace('-', '_') }}_ctx_t *ctx, uint32_t item);

{{ cookiecutter.library_name | replace('-', '_') }}_err_t {{ cookiecutter.library_name | replace('-', '_') }}_get_diag(const {{ cookiecutter.library_name | replace('-', '_') }}_ctx_t *ctx, {{ cookiecutter.library_name | replace('-', '_') }}_diag_t *out);

#endif

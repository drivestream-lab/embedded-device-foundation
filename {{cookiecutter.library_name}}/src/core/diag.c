#include "{{ cookiecutter.library_name | replace('-', '_') }}/{{ cookiecutter.library_name | replace('-', '_') }}.h"

#include "diag.h"

#include <stddef.h>

void {{ cookiecutter.library_name | replace('-', '_') }}_diag_reset({{ cookiecutter.library_name | replace('-', '_') }}_ctx_t *ctx)
{
    if (ctx == NULL) {
        return;
    } else {
        ctx->diag.init_failures = 0u;
        ctx->diag.starts = 0u;
        ctx->diag.stops = 0u;
        ctx->diag.queue_drops = 0u;
        ctx->diag.port_failures = 0u;
    }
}

void {{ cookiecutter.library_name | replace('-', '_') }}_diag_init_failure({{ cookiecutter.library_name | replace('-', '_') }}_ctx_t *ctx)
{
    if (ctx == NULL) {
        return;
    } else {
        ctx->diag.init_failures += 1u;
    }
}

void {{ cookiecutter.library_name | replace('-', '_') }}_diag_start({{ cookiecutter.library_name | replace('-', '_') }}_ctx_t *ctx)
{
    if (ctx == NULL) {
        return;
    } else {
        ctx->diag.starts += 1u;
    }
}

void {{ cookiecutter.library_name | replace('-', '_') }}_diag_stop({{ cookiecutter.library_name | replace('-', '_') }}_ctx_t *ctx)
{
    if (ctx == NULL) {
        return;
    } else {
        ctx->diag.stops += 1u;
    }
}

void {{ cookiecutter.library_name | replace('-', '_') }}_diag_queue_drop({{ cookiecutter.library_name | replace('-', '_') }}_ctx_t *ctx)
{
    if (ctx == NULL) {
        return;
    } else {
        ctx->diag.queue_drops += 1u;
    }
}

void {{ cookiecutter.library_name | replace('-', '_') }}_diag_port_failure({{ cookiecutter.library_name | replace('-', '_') }}_ctx_t *ctx)
{
    if (ctx == NULL) {
        return;
    } else {
        ctx->diag.port_failures += 1u;
    }
}

{{ cookiecutter.library_name | replace('-', '_') }}_err_t {{ cookiecutter.library_name | replace('-', '_') }}_get_diag(const {{ cookiecutter.library_name | replace('-', '_') }}_ctx_t *ctx, {{ cookiecutter.library_name | replace('-', '_') }}_diag_t *out)
{
    if ((ctx == NULL) || (out == NULL)) {
        return {{ cookiecutter.library_name | replace('-', '_') | upper }}_ERR_ARG;
    } else {
        *out = ctx->diag;
        return {{ cookiecutter.library_name | replace('-', '_') | upper }}_OK;
    }
}

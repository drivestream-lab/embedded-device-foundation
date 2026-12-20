#include "{{ cookiecutter.library_name | replace('-', '_') }}/config.h"
#include "{{ cookiecutter.library_name | replace('-', '_') }}/port_os.h"
#include "{{ cookiecutter.library_name | replace('-', '_') }}/port_platform.h"
#include "{{ cookiecutter.library_name | replace('-', '_') }}/{{ cookiecutter.library_name | replace('-', '_') }}.h"

#include "diag.h"
#include "runtime.h"

#include <stdatomic.h>
#include <stddef.h>
#include <stdint.h>

static void {{ cookiecutter.library_name | replace('-', '_') }}_runtime_worker(void *arg)
{
    {{ cookiecutter.library_name | replace('-', '_') }}_ctx_t *ctx;
    uint32_t loops;
    {{ cookiecutter.library_name | replace('-', '_') }}_err_t err;

    ctx = ({{ cookiecutter.library_name | replace('-', '_') }}_ctx_t *)arg;
    loops = 0u;
    if (ctx == NULL) {
        return;
    } else {
        while (atomic_load(&ctx->stop_req) == 0u) {
            err = {{ cookiecutter.library_name | replace('-', '_') }}_port_watchdog_kick();
            if (err != {{ cookiecutter.library_name | replace('-', '_') | upper }}_OK) {
                {{ cookiecutter.library_name | replace('-', '_') }}_diag_port_failure(ctx);
            } else {
                /* liveness reported */
            }
            err = {{ cookiecutter.library_name | replace('-', '_') }}_port_sleep_ms({{ cookiecutter.library_name | replace('-', '_') | upper }}_WORKER_SLEEP_MS);
            if (err != {{ cookiecutter.library_name | replace('-', '_') | upper }}_OK) {
                {{ cookiecutter.library_name | replace('-', '_') }}_diag_port_failure(ctx);
                break;
            } else {
                loops += 1u;
            }
            if (loops == 0u) {
                break;
            } else {
                /* bounded by stop_req; wrap ends the worker */
            }
        }
    }
}

{{ cookiecutter.library_name | replace('-', '_') }}_err_t {{ cookiecutter.library_name | replace('-', '_') }}_runtime_start({{ cookiecutter.library_name | replace('-', '_') }}_ctx_t *ctx)
{
    if (ctx == NULL) {
        return {{ cookiecutter.library_name | replace('-', '_') | upper }}_ERR_ARG;
    } else {
        atomic_store(&ctx->stop_req, 0u);
        return {{ cookiecutter.library_name | replace('-', '_') }}_port_thread_start(ctx, {{ cookiecutter.library_name | replace('-', '_') }}_runtime_worker, ctx);
    }
}

{{ cookiecutter.library_name | replace('-', '_') }}_err_t {{ cookiecutter.library_name | replace('-', '_') }}_runtime_stop({{ cookiecutter.library_name | replace('-', '_') }}_ctx_t *ctx, uint32_t budget_ms)
{
    if ((ctx == NULL) || (budget_ms == 0u)) {
        return {{ cookiecutter.library_name | replace('-', '_') | upper }}_ERR_ARG;
    } else {
        atomic_store(&ctx->stop_req, 1u);
        return {{ cookiecutter.library_name | replace('-', '_') }}_port_thread_join(ctx, budget_ms);
    }
}

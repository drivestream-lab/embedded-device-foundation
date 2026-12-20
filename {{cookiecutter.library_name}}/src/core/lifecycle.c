#include "{{ cookiecutter.library_name | replace('-', '_') }}/config.h"
#include "{{ cookiecutter.library_name | replace('-', '_') }}/extension.h"
#include "{{ cookiecutter.library_name | replace('-', '_') }}/port_bus.h"
#include "{{ cookiecutter.library_name | replace('-', '_') }}/port_codec.h"
#include "{{ cookiecutter.library_name | replace('-', '_') }}/port_msg.h"
#include "{{ cookiecutter.library_name | replace('-', '_') }}/port_os.h"
#include "{{ cookiecutter.library_name | replace('-', '_') }}/port_platform.h"
#include "{{ cookiecutter.library_name | replace('-', '_') }}/port_storage.h"
#include "{{ cookiecutter.library_name | replace('-', '_') }}/{{ cookiecutter.library_name | replace('-', '_') }}.h"
#include "{{ cookiecutter.library_name | replace('-', '_') }}/profile.h"

#include "diag.h"
#include "queue.h"
#include "runtime.h"

#include <stdatomic.h>
#include <stddef.h>
#include <stdint.h>

static void {{ cookiecutter.library_name | replace('-', '_') }}_zero_ctx({{ cookiecutter.library_name | replace('-', '_') }}_ctx_t *ctx)
{
    uint32_t i;

    ctx->inited = 0u;
    ctx->started = 0u;
    atomic_store(&ctx->stop_req, 0u);
    ctx->credential_ref = 0u;
    ctx->ext_arg = NULL;
    ctx->ext_fn = NULL;
    for (i = 0u; i < {{ cookiecutter.library_name | replace('-', '_') | upper }}_POOL_BYTES; i++) {
        ctx->pool[i] = 0u;
    }
    for (i = 0u; i < {{ cookiecutter.library_name | replace('-', '_') | upper }}_PORT_BYTES; i++) {
        ctx->port_mem[i] = 0u;
    }
    {{ cookiecutter.library_name | replace('-', '_') }}_diag_reset(ctx);
    {{ cookiecutter.library_name | replace('-', '_') }}_queue_reset(ctx);
}

{{ cookiecutter.library_name | replace('-', '_') }}_err_t {{ cookiecutter.library_name | replace('-', '_') }}_init({{ cookiecutter.library_name | replace('-', '_') }}_ctx_t *ctx, const {{ cookiecutter.library_name | replace('-', '_') }}_config_t *cfg)
{
    {{ cookiecutter.library_name | replace('-', '_') }}_err_t err;
    uint32_t now_ms;
    uint8_t utc_valid;

    if (ctx == NULL) {
        return {{ cookiecutter.library_name | replace('-', '_') | upper }}_ERR_ARG;
    } else if ((cfg == NULL) || (cfg->device_id == NULL) || (cfg->device_id[0] == '\0')) {
        {{ cookiecutter.library_name | replace('-', '_') }}_diag_init_failure(ctx);
        (void){{ cookiecutter.library_name | replace('-', '_') }}_port_log("init rejected");
        return {{ cookiecutter.library_name | replace('-', '_') | upper }}_ERR_ARG;
    } else {
        {{ cookiecutter.library_name | replace('-', '_') }}_zero_ctx(ctx);
        err = {{ cookiecutter.library_name | replace('-', '_') }}_port_mono_ms(&now_ms);
        if (err != {{ cookiecutter.library_name | replace('-', '_') | upper }}_OK) {
            {{ cookiecutter.library_name | replace('-', '_') }}_diag_port_failure(ctx);
            {{ cookiecutter.library_name | replace('-', '_') }}_diag_init_failure(ctx);
            return {{ cookiecutter.library_name | replace('-', '_') | upper }}_ERR_PORT;
        } else {
            (void)now_ms;
        }
        err = {{ cookiecutter.library_name | replace('-', '_') }}_port_utc_valid(&utc_valid);
        if (err != {{ cookiecutter.library_name | replace('-', '_') | upper }}_OK) {
            {{ cookiecutter.library_name | replace('-', '_') }}_diag_port_failure(ctx);
            {{ cookiecutter.library_name | replace('-', '_') }}_diag_init_failure(ctx);
            return {{ cookiecutter.library_name | replace('-', '_') | upper }}_ERR_PORT;
        } else {
            (void)utc_valid;
        }
        err = {{ cookiecutter.library_name | replace('-', '_') }}_port_storage_sync();
        if (err != {{ cookiecutter.library_name | replace('-', '_') | upper }}_OK) {
            {{ cookiecutter.library_name | replace('-', '_') }}_diag_port_failure(ctx);
            {{ cookiecutter.library_name | replace('-', '_') }}_diag_init_failure(ctx);
            return {{ cookiecutter.library_name | replace('-', '_') | upper }}_ERR_PORT;
        } else {
            /* storage seam ready */
        }
        err = {{ cookiecutter.library_name | replace('-', '_') }}_port_codec_ready();
        if (err != {{ cookiecutter.library_name | replace('-', '_') | upper }}_OK) {
            {{ cookiecutter.library_name | replace('-', '_') }}_diag_port_failure(ctx);
            {{ cookiecutter.library_name | replace('-', '_') }}_diag_init_failure(ctx);
            return {{ cookiecutter.library_name | replace('-', '_') | upper }}_ERR_PORT;
        } else {
            /* codec seam ready */
        }
        err = {{ cookiecutter.library_name | replace('-', '_') }}_profile_ready();
        if (err != {{ cookiecutter.library_name | replace('-', '_') | upper }}_OK) {
            {{ cookiecutter.library_name | replace('-', '_') }}_diag_init_failure(ctx);
            return {{ cookiecutter.library_name | replace('-', '_') | upper }}_ERR_PORT;
        } else {
            /* profile seam ready */
        }
        ctx->credential_ref = cfg->credential_ref;
        ctx->inited = 1u;
        (void){{ cookiecutter.library_name | replace('-', '_') }}_port_log("init ok");
        return {{ cookiecutter.library_name | replace('-', '_') | upper }}_OK;
    }
}

{{ cookiecutter.library_name | replace('-', '_') }}_err_t {{ cookiecutter.library_name | replace('-', '_') }}_ext_register({{ cookiecutter.library_name | replace('-', '_') }}_ctx_t *ctx, {{ cookiecutter.library_name | replace('-', '_') }}_ext_fn fn, void *arg)
{
    if ((ctx == NULL) || (fn == NULL)) {
        return {{ cookiecutter.library_name | replace('-', '_') | upper }}_ERR_ARG;
    } else if ((ctx->inited == 0u) || (ctx->started != 0u)) {
        return {{ cookiecutter.library_name | replace('-', '_') | upper }}_ERR_STATE;
    } else {
        ctx->ext_fn = fn;
        ctx->ext_arg = arg;
        return {{ cookiecutter.library_name | replace('-', '_') | upper }}_OK;
    }
}

{{ cookiecutter.library_name | replace('-', '_') }}_err_t {{ cookiecutter.library_name | replace('-', '_') }}_start({{ cookiecutter.library_name | replace('-', '_') }}_ctx_t *ctx)
{
    {{ cookiecutter.library_name | replace('-', '_') }}_err_t err;

    if (ctx == NULL) {
        return {{ cookiecutter.library_name | replace('-', '_') | upper }}_ERR_ARG;
    } else if ((ctx->inited == 0u) || (ctx->started != 0u)) {
        return {{ cookiecutter.library_name | replace('-', '_') | upper }}_ERR_STATE;
    } else {
        err = {{ cookiecutter.library_name | replace('-', '_') }}_port_bus_open();
        if (err != {{ cookiecutter.library_name | replace('-', '_') | upper }}_OK) {
            {{ cookiecutter.library_name | replace('-', '_') }}_diag_port_failure(ctx);
            return {{ cookiecutter.library_name | replace('-', '_') | upper }}_ERR_PORT;
        } else {
            /* bus seam ready */
        }
        err = {{ cookiecutter.library_name | replace('-', '_') }}_port_msg_open(ctx->credential_ref);
        if (err != {{ cookiecutter.library_name | replace('-', '_') | upper }}_OK) {
            {{ cookiecutter.library_name | replace('-', '_') }}_diag_port_failure(ctx);
            return {{ cookiecutter.library_name | replace('-', '_') | upper }}_ERR_PORT;
        } else {
            /* messaging seam ready */
        }
        err = {{ cookiecutter.library_name | replace('-', '_') }}_runtime_start(ctx);
        if (err != {{ cookiecutter.library_name | replace('-', '_') | upper }}_OK) {
            {{ cookiecutter.library_name | replace('-', '_') }}_diag_port_failure(ctx);
            return err;
        } else {
            ctx->started = 1u;
            {{ cookiecutter.library_name | replace('-', '_') }}_diag_start(ctx);
            (void){{ cookiecutter.library_name | replace('-', '_') }}_port_log("start ok");
            return {{ cookiecutter.library_name | replace('-', '_') | upper }}_OK;
        }
    }
}

{{ cookiecutter.library_name | replace('-', '_') }}_err_t {{ cookiecutter.library_name | replace('-', '_') }}_stop({{ cookiecutter.library_name | replace('-', '_') }}_ctx_t *ctx, uint32_t budget_ms)
{
    {{ cookiecutter.library_name | replace('-', '_') }}_err_t err;

    if (ctx == NULL) {
        return {{ cookiecutter.library_name | replace('-', '_') | upper }}_ERR_ARG;
    } else if (ctx->started == 0u) {
        return {{ cookiecutter.library_name | replace('-', '_') | upper }}_ERR_STATE;
    } else if (budget_ms == 0u) {
        return {{ cookiecutter.library_name | replace('-', '_') | upper }}_ERR_ARG;
    } else {
        err = {{ cookiecutter.library_name | replace('-', '_') }}_runtime_stop(ctx, budget_ms);
        if (err != {{ cookiecutter.library_name | replace('-', '_') | upper }}_OK) {
            {{ cookiecutter.library_name | replace('-', '_') }}_diag_port_failure(ctx);
            return err;
        } else {
            ctx->started = 0u;
            {{ cookiecutter.library_name | replace('-', '_') }}_diag_stop(ctx);
            (void){{ cookiecutter.library_name | replace('-', '_') }}_port_log("stop ok");
            return {{ cookiecutter.library_name | replace('-', '_') | upper }}_OK;
        }
    }
}

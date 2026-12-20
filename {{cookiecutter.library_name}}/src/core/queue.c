#include "{{ cookiecutter.library_name | replace('-', '_') }}/config.h"
#include "{{ cookiecutter.library_name | replace('-', '_') }}/{{ cookiecutter.library_name | replace('-', '_') }}.h"

#include "diag.h"
#include "queue.h"

#include <stddef.h>
#include <stdint.h>

void {{ cookiecutter.library_name | replace('-', '_') }}_queue_reset({{ cookiecutter.library_name | replace('-', '_') }}_ctx_t *ctx)
{
    uint32_t i;

    if (ctx == NULL) {
        return;
    } else {
        for (i = 0u; i < {{ cookiecutter.library_name | replace('-', '_') | upper }}_QUEUE_DEPTH; i++) {
            ctx->queue_buf[i] = 0u;
        }
        ctx->queue_head = 0u;
        ctx->queue_tail = 0u;
        ctx->queue_count = 0u;
    }
}

{{ cookiecutter.library_name | replace('-', '_') }}_err_t {{ cookiecutter.library_name | replace('-', '_') }}_queue_push({{ cookiecutter.library_name | replace('-', '_') }}_ctx_t *ctx, uint32_t item)
{
    if (ctx == NULL) {
        return {{ cookiecutter.library_name | replace('-', '_') | upper }}_ERR_ARG;
    } else if (ctx->queue_count >= {{ cookiecutter.library_name | replace('-', '_') | upper }}_QUEUE_DEPTH) {
        {{ cookiecutter.library_name | replace('-', '_') }}_diag_queue_drop(ctx);
        return {{ cookiecutter.library_name | replace('-', '_') | upper }}_ERR_FULL;
    } else {
        ctx->queue_buf[ctx->queue_tail] = item;
        ctx->queue_tail += 1u;
        if (ctx->queue_tail >= {{ cookiecutter.library_name | replace('-', '_') | upper }}_QUEUE_DEPTH) {
            ctx->queue_tail = 0u;
        } else {
            /* keep tail */
        }
        ctx->queue_count += 1u;
        return {{ cookiecutter.library_name | replace('-', '_') | upper }}_OK;
    }
}

{{ cookiecutter.library_name | replace('-', '_') }}_err_t {{ cookiecutter.library_name | replace('-', '_') }}_queue_put({{ cookiecutter.library_name | replace('-', '_') }}_ctx_t *ctx, uint32_t item)
{
    if ((ctx == NULL) || (ctx->inited == 0u)) {
        return {{ cookiecutter.library_name | replace('-', '_') | upper }}_ERR_ARG;
    } else {
        return {{ cookiecutter.library_name | replace('-', '_') }}_queue_push(ctx, item);
    }
}

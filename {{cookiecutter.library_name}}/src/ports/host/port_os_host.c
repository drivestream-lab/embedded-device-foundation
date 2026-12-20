#define _POSIX_C_SOURCE 200809L

#include "{{ cookiecutter.library_name | replace('-', '_') }}/port_os.h"
#include "{{ cookiecutter.library_name | replace('-', '_') }}/{{ cookiecutter.library_name | replace('-', '_') }}.h"

#include <pthread.h>
#include <stdatomic.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <time.h>

typedef struct {
    pthread_t thread;
    {{ cookiecutter.library_name | replace('-', '_') }}_thread_fn fn;
    void *arg;
    atomic_uint_least32_t done;
    uint8_t started;
} host_os_state_t;

static host_os_state_t *host_os_state({{ cookiecutter.library_name | replace('-', '_') }}_ctx_t *ctx)
{
    return (host_os_state_t *)(void *)ctx->port_mem;
}

static void *host_os_trampoline(void *arg)
{
    {{ cookiecutter.library_name | replace('-', '_') }}_ctx_t *ctx;
    host_os_state_t *st;

    ctx = ({{ cookiecutter.library_name | replace('-', '_') }}_ctx_t *)arg;
    st = host_os_state(ctx);
    if (st->fn != NULL) {
        st->fn(st->arg);
    } else {
        /* nothing to run */
    }
    atomic_store(&st->done, 1u);
    return NULL;
}

{{ cookiecutter.library_name | replace('-', '_') }}_err_t {{ cookiecutter.library_name | replace('-', '_') }}_port_log(const char *msg)
{
    if (msg == NULL) {
        return {{ cookiecutter.library_name | replace('-', '_') | upper }}_ERR_ARG;
    } else if (fprintf(stderr, "%s\n", msg) < 0) {
        return {{ cookiecutter.library_name | replace('-', '_') | upper }}_ERR_PORT;
    } else {
        return {{ cookiecutter.library_name | replace('-', '_') | upper }}_OK;
    }
}

{{ cookiecutter.library_name | replace('-', '_') }}_err_t {{ cookiecutter.library_name | replace('-', '_') }}_port_mono_ms(uint32_t *out_ms)
{
    struct timespec ts;
    uint64_t ms;

    if (out_ms == NULL) {
        return {{ cookiecutter.library_name | replace('-', '_') | upper }}_ERR_ARG;
    } else if (clock_gettime(CLOCK_MONOTONIC, &ts) != 0) {
        return {{ cookiecutter.library_name | replace('-', '_') | upper }}_ERR_PORT;
    } else {
        ms = ((uint64_t)ts.tv_sec * 1000u) + ((uint64_t)ts.tv_nsec / 1000000u);
        *out_ms = (uint32_t)ms;
        return {{ cookiecutter.library_name | replace('-', '_') | upper }}_OK;
    }
}

{{ cookiecutter.library_name | replace('-', '_') }}_err_t {{ cookiecutter.library_name | replace('-', '_') }}_port_sleep_ms(uint32_t ms)
{
    struct timespec ts;

    ts.tv_sec = (time_t)(ms / 1000u);
    ts.tv_nsec = (long)((ms % 1000u) * 1000000u);
    if (nanosleep(&ts, NULL) != 0) {
        return {{ cookiecutter.library_name | replace('-', '_') | upper }}_ERR_PORT;
    } else {
        return {{ cookiecutter.library_name | replace('-', '_') | upper }}_OK;
    }
}

{{ cookiecutter.library_name | replace('-', '_') }}_err_t {{ cookiecutter.library_name | replace('-', '_') }}_port_thread_start({{ cookiecutter.library_name | replace('-', '_') }}_ctx_t *ctx, {{ cookiecutter.library_name | replace('-', '_') }}_thread_fn fn,
                                                void *arg)
{
    host_os_state_t *st;
    int rc;

    if ((ctx == NULL) || (fn == NULL)) {
        return {{ cookiecutter.library_name | replace('-', '_') | upper }}_ERR_ARG;
    } else if (sizeof(host_os_state_t) > {{ cookiecutter.library_name | replace('-', '_') | upper }}_PORT_BYTES) {
        return {{ cookiecutter.library_name | replace('-', '_') | upper }}_ERR_PORT;
    } else {
        st = host_os_state(ctx);
        st->fn = fn;
        st->arg = arg;
        st->started = 0u;
        atomic_store(&st->done, 0u);
        rc = pthread_create(&st->thread, NULL, host_os_trampoline, ctx);
        if (rc != 0) {
            return {{ cookiecutter.library_name | replace('-', '_') | upper }}_ERR_PORT;
        } else {
            st->started = 1u;
            return {{ cookiecutter.library_name | replace('-', '_') | upper }}_OK;
        }
    }
}

{{ cookiecutter.library_name | replace('-', '_') }}_err_t {{ cookiecutter.library_name | replace('-', '_') }}_port_thread_join({{ cookiecutter.library_name | replace('-', '_') }}_ctx_t *ctx, uint32_t budget_ms)
{
    host_os_state_t *st;
    uint32_t start_ms;
    uint32_t now_ms;
    uint32_t elapsed;
    {{ cookiecutter.library_name | replace('-', '_') }}_err_t err;

    if ((ctx == NULL) || (budget_ms == 0u)) {
        return {{ cookiecutter.library_name | replace('-', '_') | upper }}_ERR_ARG;
    } else {
        st = host_os_state(ctx);
        if (st->started == 0u) {
            return {{ cookiecutter.library_name | replace('-', '_') | upper }}_ERR_STATE;
        } else {
            err = {{ cookiecutter.library_name | replace('-', '_') }}_port_mono_ms(&start_ms);
            if (err != {{ cookiecutter.library_name | replace('-', '_') | upper }}_OK) {
                return err;
            } else {
                /* timed wait */
            }
            while (atomic_load(&st->done) == 0u) {
                err = {{ cookiecutter.library_name | replace('-', '_') }}_port_mono_ms(&now_ms);
                if (err != {{ cookiecutter.library_name | replace('-', '_') | upper }}_OK) {
                    return err;
                } else {
                    elapsed = now_ms - start_ms;
                }
                if (elapsed >= budget_ms) {
                    return {{ cookiecutter.library_name | replace('-', '_') | upper }}_ERR_TIMEOUT;
                } else {
                    err = {{ cookiecutter.library_name | replace('-', '_') }}_port_sleep_ms(1u);
                    if (err != {{ cookiecutter.library_name | replace('-', '_') | upper }}_OK) {
                        return err;
                    } else {
                        /* keep waiting */
                    }
                }
            }
            if (pthread_join(st->thread, NULL) != 0) {
                return {{ cookiecutter.library_name | replace('-', '_') | upper }}_ERR_PORT;
            } else {
                st->started = 0u;
                return {{ cookiecutter.library_name | replace('-', '_') | upper }}_OK;
            }
        }
    }
}

#ifndef {{ cookiecutter.library_name | replace('-', '_') | upper }}_PORT_OS_H
#define {{ cookiecutter.library_name | replace('-', '_') | upper }}_PORT_OS_H

#include "{{ cookiecutter.library_name | replace('-', '_') }}/{{ cookiecutter.library_name | replace('-', '_') }}.h"

#include <stdint.h>

typedef void (*{{ cookiecutter.library_name | replace('-', '_') }}_thread_fn)(void *arg);

{{ cookiecutter.library_name | replace('-', '_') }}_err_t {{ cookiecutter.library_name | replace('-', '_') }}_port_log(const char *msg);

{{ cookiecutter.library_name | replace('-', '_') }}_err_t {{ cookiecutter.library_name | replace('-', '_') }}_port_mono_ms(uint32_t *out_ms);

{{ cookiecutter.library_name | replace('-', '_') }}_err_t {{ cookiecutter.library_name | replace('-', '_') }}_port_sleep_ms(uint32_t ms);

{{ cookiecutter.library_name | replace('-', '_') }}_err_t {{ cookiecutter.library_name | replace('-', '_') }}_port_thread_start({{ cookiecutter.library_name | replace('-', '_') }}_ctx_t *ctx, {{ cookiecutter.library_name | replace('-', '_') }}_thread_fn fn,
                                                void *arg);

{{ cookiecutter.library_name | replace('-', '_') }}_err_t {{ cookiecutter.library_name | replace('-', '_') }}_port_thread_join({{ cookiecutter.library_name | replace('-', '_') }}_ctx_t *ctx, uint32_t budget_ms);

#endif

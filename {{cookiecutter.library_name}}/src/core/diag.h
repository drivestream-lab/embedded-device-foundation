#ifndef {{ cookiecutter.library_name | replace('-', '_') | upper }}_DIAG_H
#define {{ cookiecutter.library_name | replace('-', '_') | upper }}_DIAG_H

#include "{{ cookiecutter.library_name | replace('-', '_') }}/{{ cookiecutter.library_name | replace('-', '_') }}.h"

void {{ cookiecutter.library_name | replace('-', '_') }}_diag_reset({{ cookiecutter.library_name | replace('-', '_') }}_ctx_t *ctx);
void {{ cookiecutter.library_name | replace('-', '_') }}_diag_init_failure({{ cookiecutter.library_name | replace('-', '_') }}_ctx_t *ctx);
void {{ cookiecutter.library_name | replace('-', '_') }}_diag_start({{ cookiecutter.library_name | replace('-', '_') }}_ctx_t *ctx);
void {{ cookiecutter.library_name | replace('-', '_') }}_diag_stop({{ cookiecutter.library_name | replace('-', '_') }}_ctx_t *ctx);
void {{ cookiecutter.library_name | replace('-', '_') }}_diag_queue_drop({{ cookiecutter.library_name | replace('-', '_') }}_ctx_t *ctx);
void {{ cookiecutter.library_name | replace('-', '_') }}_diag_port_failure({{ cookiecutter.library_name | replace('-', '_') }}_ctx_t *ctx);

#endif

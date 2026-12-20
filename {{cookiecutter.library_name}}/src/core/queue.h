#ifndef {{ cookiecutter.library_name | replace('-', '_') | upper }}_QUEUE_H
#define {{ cookiecutter.library_name | replace('-', '_') | upper }}_QUEUE_H

#include "{{ cookiecutter.library_name | replace('-', '_') }}/{{ cookiecutter.library_name | replace('-', '_') }}.h"

void {{ cookiecutter.library_name | replace('-', '_') }}_queue_reset({{ cookiecutter.library_name | replace('-', '_') }}_ctx_t *ctx);

{{ cookiecutter.library_name | replace('-', '_') }}_err_t {{ cookiecutter.library_name | replace('-', '_') }}_queue_push({{ cookiecutter.library_name | replace('-', '_') }}_ctx_t *ctx, uint32_t item);

#endif

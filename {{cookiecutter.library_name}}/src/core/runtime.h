#ifndef {{ cookiecutter.library_name | replace('-', '_') | upper }}_RUNTIME_H
#define {{ cookiecutter.library_name | replace('-', '_') | upper }}_RUNTIME_H

#include "{{ cookiecutter.library_name | replace('-', '_') }}/{{ cookiecutter.library_name | replace('-', '_') }}.h"

{{ cookiecutter.library_name | replace('-', '_') }}_err_t {{ cookiecutter.library_name | replace('-', '_') }}_runtime_start({{ cookiecutter.library_name | replace('-', '_') }}_ctx_t *ctx);

{{ cookiecutter.library_name | replace('-', '_') }}_err_t {{ cookiecutter.library_name | replace('-', '_') }}_runtime_stop({{ cookiecutter.library_name | replace('-', '_') }}_ctx_t *ctx, uint32_t budget_ms);

#endif

#ifndef {{ cookiecutter.library_name | replace('-', '_') | upper }}_EXTENSION_H
#define {{ cookiecutter.library_name | replace('-', '_') | upper }}_EXTENSION_H

#include "{{ cookiecutter.library_name | replace('-', '_') }}/{{ cookiecutter.library_name | replace('-', '_') }}.h"

typedef {{ cookiecutter.library_name | replace('-', '_') }}_err_t (*{{ cookiecutter.library_name | replace('-', '_') }}_ext_fn)(void *arg);

{{ cookiecutter.library_name | replace('-', '_') }}_err_t {{ cookiecutter.library_name | replace('-', '_') }}_ext_register({{ cookiecutter.library_name | replace('-', '_') }}_ctx_t *ctx, {{ cookiecutter.library_name | replace('-', '_') }}_ext_fn fn,
                                           void *arg);

#endif

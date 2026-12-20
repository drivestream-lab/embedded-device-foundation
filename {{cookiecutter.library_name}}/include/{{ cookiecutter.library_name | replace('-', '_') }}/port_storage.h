#ifndef {{ cookiecutter.library_name | replace('-', '_') | upper }}_PORT_STORAGE_H
#define {{ cookiecutter.library_name | replace('-', '_') | upper }}_PORT_STORAGE_H

#include "{{ cookiecutter.library_name | replace('-', '_') }}/{{ cookiecutter.library_name | replace('-', '_') }}.h"

#include <stdint.h>

{{ cookiecutter.library_name | replace('-', '_') }}_err_t {{ cookiecutter.library_name | replace('-', '_') }}_port_storage_sync(void);

#endif

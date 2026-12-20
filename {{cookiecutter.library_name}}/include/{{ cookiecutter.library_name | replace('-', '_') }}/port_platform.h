#ifndef {{ cookiecutter.library_name | replace('-', '_') | upper }}_PORT_PLATFORM_H
#define {{ cookiecutter.library_name | replace('-', '_') | upper }}_PORT_PLATFORM_H

#include "{{ cookiecutter.library_name | replace('-', '_') }}/{{ cookiecutter.library_name | replace('-', '_') }}.h"

#include <stdint.h>

{{ cookiecutter.library_name | replace('-', '_') }}_err_t {{ cookiecutter.library_name | replace('-', '_') }}_port_watchdog_kick(void);

{{ cookiecutter.library_name | replace('-', '_') }}_err_t {{ cookiecutter.library_name | replace('-', '_') }}_port_utc_valid(uint8_t *out_valid);

#endif

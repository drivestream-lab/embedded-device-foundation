#ifndef {{ cookiecutter.library_name | replace('-', '_') | upper }}_PORT_BUS_H
#define {{ cookiecutter.library_name | replace('-', '_') | upper }}_PORT_BUS_H

#include "{{ cookiecutter.library_name | replace('-', '_') }}/{{ cookiecutter.library_name | replace('-', '_') }}.h"

{{ cookiecutter.library_name | replace('-', '_') }}_err_t {{ cookiecutter.library_name | replace('-', '_') }}_port_bus_open(void);

#endif

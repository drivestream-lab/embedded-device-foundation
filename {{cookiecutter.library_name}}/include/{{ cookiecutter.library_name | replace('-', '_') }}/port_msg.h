#ifndef {{ cookiecutter.library_name | replace('-', '_') | upper }}_PORT_MSG_H
#define {{ cookiecutter.library_name | replace('-', '_') | upper }}_PORT_MSG_H

#include "{{ cookiecutter.library_name | replace('-', '_') }}/{{ cookiecutter.library_name | replace('-', '_') }}.h"

#include <stdint.h>

{{ cookiecutter.library_name | replace('-', '_') }}_err_t {{ cookiecutter.library_name | replace('-', '_') }}_port_msg_open(uint32_t credential_ref);

#endif

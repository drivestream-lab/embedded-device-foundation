#include "{{ cookiecutter.library_name | replace('-', '_') }}/port_msg.h"

#include <stdint.h>

{{ cookiecutter.library_name | replace('-', '_') }}_err_t {{ cookiecutter.library_name | replace('-', '_') }}_port_msg_open(uint32_t credential_ref)
{
    if (credential_ref == 0u) {
        return {{ cookiecutter.library_name | replace('-', '_') | upper }}_ERR_ARG;
    } else {
        return {{ cookiecutter.library_name | replace('-', '_') | upper }}_OK;
    }
}

#include "{{ cookiecutter.library_name | replace('-', '_') }}/port_platform.h"

#include <stddef.h>
#include <stdint.h>

{{ cookiecutter.library_name | replace('-', '_') }}_err_t {{ cookiecutter.library_name | replace('-', '_') }}_port_watchdog_kick(void)
{
    return {{ cookiecutter.library_name | replace('-', '_') | upper }}_OK;
}

{{ cookiecutter.library_name | replace('-', '_') }}_err_t {{ cookiecutter.library_name | replace('-', '_') }}_port_utc_valid(uint8_t *out_valid)
{
    if (out_valid == NULL) {
        return {{ cookiecutter.library_name | replace('-', '_') | upper }}_ERR_ARG;
    } else {
        *out_valid = 0u;
        return {{ cookiecutter.library_name | replace('-', '_') | upper }}_OK;
    }
}

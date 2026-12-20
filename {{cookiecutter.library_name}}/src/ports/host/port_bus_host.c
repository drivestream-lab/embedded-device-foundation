#include "{{ cookiecutter.library_name | replace('-', '_') }}/port_bus.h"

{{ cookiecutter.library_name | replace('-', '_') }}_err_t {{ cookiecutter.library_name | replace('-', '_') }}_port_bus_open(void)
{
    return {{ cookiecutter.library_name | replace('-', '_') | upper }}_OK;
}

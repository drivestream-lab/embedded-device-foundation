#include "{{ cookiecutter.library_name | replace('-', '_') }}/port_storage.h"

{{ cookiecutter.library_name | replace('-', '_') }}_err_t {{ cookiecutter.library_name | replace('-', '_') }}_port_storage_sync(void)
{
    return {{ cookiecutter.library_name | replace('-', '_') | upper }}_OK;
}

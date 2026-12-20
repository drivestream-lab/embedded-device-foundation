#include "{{ cookiecutter.library_name | replace('-', '_') }}/profile.h"

{{ cookiecutter.library_name | replace('-', '_') }}_err_t {{ cookiecutter.library_name | replace('-', '_') }}_profile_ready(void)
{
    return {{ cookiecutter.library_name | replace('-', '_') | upper }}_OK;
}

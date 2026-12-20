#include "{{ cookiecutter.library_name | replace('-', '_') }}/port_codec.h"

{{ cookiecutter.library_name | replace('-', '_') }}_err_t {{ cookiecutter.library_name | replace('-', '_') }}_port_codec_ready(void)
{
    return {{ cookiecutter.library_name | replace('-', '_') | upper }}_OK;
}

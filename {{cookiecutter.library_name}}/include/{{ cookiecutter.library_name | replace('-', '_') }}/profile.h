#ifndef {{ cookiecutter.library_name | replace('-', '_') | upper }}_PROFILE_H
#define {{ cookiecutter.library_name | replace('-', '_') | upper }}_PROFILE_H

#include "{{ cookiecutter.library_name | replace('-', '_') }}/{{ cookiecutter.library_name | replace('-', '_') }}.h"

{{ cookiecutter.library_name | replace('-', '_') }}_err_t {{ cookiecutter.library_name | replace('-', '_') }}_profile_ready(void);

#endif

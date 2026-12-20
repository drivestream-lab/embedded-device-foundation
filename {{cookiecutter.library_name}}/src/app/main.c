#include "{{ cookiecutter.library_name | replace('-', '_') }}/config.h"
#include "{{ cookiecutter.library_name | replace('-', '_') }}/{{ cookiecutter.library_name | replace('-', '_') }}.h"

int main(void)
{
    {{ cookiecutter.library_name | replace('-', '_') }}_ctx_t ctx;
    {{ cookiecutter.library_name | replace('-', '_') }}_config_t cfg;
    {{ cookiecutter.library_name | replace('-', '_') }}_err_t err;

    cfg.device_id = "host-device";
    cfg.credential_ref = 1u;

    err = {{ cookiecutter.library_name | replace('-', '_') }}_init(&ctx, &cfg);
    if (err != {{ cookiecutter.library_name | replace('-', '_') | upper }}_OK) {
        return 1;
    } else {
        /* continue */
    }
    err = {{ cookiecutter.library_name | replace('-', '_') }}_start(&ctx);
    if (err != {{ cookiecutter.library_name | replace('-', '_') | upper }}_OK) {
        return 1;
    } else {
        /* continue */
    }
    err = {{ cookiecutter.library_name | replace('-', '_') }}_stop(&ctx, {{ cookiecutter.library_name | replace('-', '_') | upper }}_STOP_BUDGET_MS);
    if (err != {{ cookiecutter.library_name | replace('-', '_') | upper }}_OK) {
        return 1;
    } else {
        return 0;
    }
}

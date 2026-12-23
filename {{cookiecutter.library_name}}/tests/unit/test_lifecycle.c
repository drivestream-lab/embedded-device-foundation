#include "{{ cookiecutter.library_name | replace('-', '_') }}/config.h"
#include "{{ cookiecutter.library_name | replace('-', '_') }}/extension.h"
#include "{{ cookiecutter.library_name | replace('-', '_') }}/port_os.h"
#include "{{ cookiecutter.library_name | replace('-', '_') }}/{{ cookiecutter.library_name | replace('-', '_') }}.h"

#include "host_run_dir.h"
#include "test_run_dir.h"

#include <stdint.h>
#include <stdio.h>
#include <string.h>

static uint32_t g_fails;

static void expect_ok({{ cookiecutter.library_name | replace('-', '_') }}_err_t err, const char *what)
{
    if (err != {{ cookiecutter.library_name | replace('-', '_') | upper }}_OK) {
        (void)fprintf(stderr, "FAIL: %s\n", what);
        g_fails += 1u;
    } else {
        /* pass */
    }
}

static void expect_err({{ cookiecutter.library_name | replace('-', '_') }}_err_t err, const char *what)
{
    if (err == {{ cookiecutter.library_name | replace('-', '_') | upper }}_OK) {
        (void)fprintf(stderr, "FAIL: %s\n", what);
        g_fails += 1u;
    } else {
        /* pass */
    }
}

/* Test run isolation: this run has a run folder outside the checkout, and
 * the host ports and the tests resolve a run-time file to the same place. */
static void expect_run_folder(void)
{
    static const char probe[] = "run-folder-probe";
    FILE *fp;
    int ch;

    if (test_run_dir_outside_checkout() == 0) {
        (void)fprintf(stderr, "FAIL: run folder missing or inside the checkout\n");
        g_fails += 1u;
        return;
    } else {
        /* isolated */
    }
    fp = host_run_open(probe, "wb");
    if ((fp == NULL) || (fputc('x', fp) == EOF) || (fclose(fp) != 0)) {
        (void)fprintf(stderr, "FAIL: host port could not write in the run folder\n");
        g_fails += 1u;
        return;
    } else {
        /* written by the port helper */
    }
    fp = fopen(test_run_path(probe), "rb");
    if (fp == NULL) {
        (void)fprintf(stderr, "FAIL: test and host port disagree on the run folder\n");
        g_fails += 1u;
    } else {
        ch = fgetc(fp);
        (void)fclose(fp);
        if (ch != 'x') {
            (void)fprintf(stderr, "FAIL: run folder probe read back wrong\n");
            g_fails += 1u;
        } else {
            /* same file */
        }
    }
    (void)host_run_remove(probe);
}

static {{ cookiecutter.library_name | replace('-', '_') }}_err_t ext_ok(void *arg)
{
    (void)arg;
    return {{ cookiecutter.library_name | replace('-', '_') | upper }}_OK;
}

int main(void)
{
    {{ cookiecutter.library_name | replace('-', '_') }}_ctx_t ctx;
    {{ cookiecutter.library_name | replace('-', '_') }}_config_t cfg;
    {{ cookiecutter.library_name | replace('-', '_') }}_diag_t diag;
    uint32_t now_ms;
    uint32_t i;

    g_fails = 0u;
    (void)memset(&ctx, 0, sizeof(ctx));
    expect_err({{ cookiecutter.library_name | replace('-', '_') }}_init(NULL, NULL), "null ctx");
    expect_err({{ cookiecutter.library_name | replace('-', '_') }}_init(&ctx, NULL), "null init");
    expect_ok({{ cookiecutter.library_name | replace('-', '_') }}_get_diag(&ctx, &diag), "diag after reject");
    if (diag.init_failures != 1u) {
        (void)fprintf(stderr, "FAIL: init failure counter\n");
        g_fails += 1u;
    } else {
        /* pass */
    }

    cfg.device_id = "unit-device";
    cfg.credential_ref = 7u;
    expect_ok({{ cookiecutter.library_name | replace('-', '_') }}_init(&ctx, &cfg), "init");
    expect_ok({{ cookiecutter.library_name | replace('-', '_') }}_ext_register(&ctx, ext_ok, NULL), "register before start");
    expect_ok({{ cookiecutter.library_name | replace('-', '_') }}_start(&ctx), "start");
    expect_err({{ cookiecutter.library_name | replace('-', '_') }}_start(&ctx), "double start");
    expect_err({{ cookiecutter.library_name | replace('-', '_') }}_ext_register(&ctx, ext_ok, NULL), "register after start");
    for (i = 0u; i < {{ cookiecutter.library_name | replace('-', '_') | upper }}_QUEUE_DEPTH; i++) {
        expect_ok({{ cookiecutter.library_name | replace('-', '_') }}_queue_put(&ctx, i), "queue put");
    }
    expect_err({{ cookiecutter.library_name | replace('-', '_') }}_queue_put(&ctx, 99u), "queue full");
    expect_ok({{ cookiecutter.library_name | replace('-', '_') }}_get_diag(&ctx, &diag), "diag after drop");
    if (diag.queue_drops != 1u) {
        (void)fprintf(stderr, "FAIL: queue drop counter\n");
        g_fails += 1u;
    } else {
        /* pass */
    }
    expect_err({{ cookiecutter.library_name | replace('-', '_') }}_stop(&ctx, 0u), "zero budget");
    expect_ok({{ cookiecutter.library_name | replace('-', '_') }}_stop(&ctx, {{ cookiecutter.library_name | replace('-', '_') | upper }}_STOP_BUDGET_MS), "stop");
    expect_err({{ cookiecutter.library_name | replace('-', '_') }}_port_mono_ms(NULL), "clock null");
    expect_ok({{ cookiecutter.library_name | replace('-', '_') }}_port_mono_ms(&now_ms), "clock");
    (void)now_ms;
    expect_err({{ cookiecutter.library_name | replace('-', '_') }}_get_diag(&ctx, NULL), "diag null");
    expect_run_folder();

    if (g_fails != 0u) {
        return 1;
    } else {
        (void)fprintf(stderr, "OK: lifecycle\n");
        return 0;
    }
}

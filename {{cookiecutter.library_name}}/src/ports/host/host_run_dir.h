#ifndef {{ cookiecutter.library_name | replace('-', '_') | upper }}_HOST_RUN_DIR_H
#define {{ cookiecutter.library_name | replace('-', '_') | upper }}_HOST_RUN_DIR_H

/* Run-time files of the host ports: the store, fault and replay flags,
 * captures and outbound logs. They live in the run folder named by
 * {{ cookiecutter.library_name | replace('-', '_') | upper }}_RUN_DIR, which scripts/run_tests.sh creates fresh in the
 * system temp folder for each test run (embedded-device-rules,
 * testing-verify-flows.mdc, "Test run isolation"). Open them by name through
 * these helpers; never with a literal path.
 *
 * With {{ cookiecutter.library_name | replace('-', '_') | upper }}_RUN_DIR unset (a manual `make run`) they live in
 * build/run, which git ignores. Tests never rely on that fallback. */

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

static inline const char *host_run_dir(void)
{
    const char *dir;

    dir = getenv("{{ cookiecutter.library_name | replace('-', '_') | upper }}_RUN_DIR");
    if ((dir == NULL) || (dir[0] == '\0')) {
        return "build/run";
    } else {
        return dir;
    }
}

/* Writes "<run folder>/<name>" to out. Returns 0, or -1 if it does not fit. */
static inline int host_run_path(const char *name, char *out, size_t cap)
{
    int n;

    if ((name == NULL) || (out == NULL) || (cap == 0u)) {
        return -1;
    } else {
        n = snprintf(out, cap, "%s/%s", host_run_dir(), name);
        if ((n < 0) || ((size_t)n >= cap)) {
            return -1;
        } else {
            return 0;
        }
    }
}

static inline FILE *host_run_open(const char *name, const char *mode)
{
    char path[512];

    if (host_run_path(name, path, sizeof(path)) != 0) {
        return NULL;
    } else {
        return fopen(path, mode);
    }
}

static inline int host_run_remove(const char *name)
{
    char path[512];

    if (host_run_path(name, path, sizeof(path)) != 0) {
        return -1;
    } else {
        return remove(path);
    }
}

#endif

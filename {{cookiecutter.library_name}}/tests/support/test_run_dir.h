#ifndef {{ cookiecutter.library_name | replace('-', '_') | upper }}_TEST_RUN_DIR_H
#define {{ cookiecutter.library_name | replace('-', '_') | upper }}_TEST_RUN_DIR_H

/* Paths of run-time files a test writes or hands to the library: flags,
 * captures, a per-test store. They live in the run folder that
 * scripts/run_tests.sh creates for this run and names in
 * {{ cookiecutter.library_name | replace('-', '_') | upper }}_RUN_DIR (embedded-device-rules, testing-verify-flows.mdc,
 * "Test run isolation"). Build products a test generates (sources to
 * compile, binaries) stay in the build folder. */

#include <stdatomic.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define TEST_RUN_PATH_RING 16u
#define TEST_RUN_PATH_CAP 512u

/* The run folder, or NULL when the test was not started by the runner. */
static inline const char *test_run_dir(void)
{
    const char *dir;

    dir = getenv("{{ cookiecutter.library_name | replace('-', '_') | upper }}_RUN_DIR");
    if ((dir == NULL) || (dir[0] == '\0')) {
        return NULL;
    } else {
        return dir;
    }
}

/* "<run folder>/<name>". The result stays valid for the next 15 calls. A test
 * run outside the runner stops here rather than write into the checkout. */
static inline const char *test_run_path(const char *name)
{
    static char ring[TEST_RUN_PATH_RING][TEST_RUN_PATH_CAP];
    static atomic_uint next;
    const char *dir;
    char *out;
    int n;

    dir = test_run_dir();
    if (dir == NULL) {
        (void)fprintf(stderr, "FAIL: {{ cookiecutter.library_name | replace('-', '_') | upper }}_RUN_DIR is not set; run tests with "
                              "make test or scripts/run_tests.sh\n");
        exit(2);
    } else {
        out = ring[atomic_fetch_add(&next, 1u) % TEST_RUN_PATH_RING];
        n = snprintf(out, TEST_RUN_PATH_CAP, "%s/%s", dir, (name == NULL) ? "" : name);
        if ((n < 0) || ((size_t)n >= TEST_RUN_PATH_CAP)) {
            (void)fprintf(stderr, "FAIL: run path too long for %s\n", name);
            exit(2);
        } else {
            return out;
        }
    }
}

/* 1 when the run folder is outside the current working directory (the
 * checkout, for make test), else 0. */
static inline int test_run_dir_outside_checkout(void)
{
    char cwd[TEST_RUN_PATH_CAP];
    const char *dir;
    size_t len;

    dir = test_run_dir();
    if ((dir == NULL) || (getcwd(cwd, sizeof(cwd)) == NULL)) {
        return 0;
    } else {
        len = strlen(cwd);
        if ((strncmp(dir, cwd, len) == 0) && ((dir[len] == '/') || (dir[len] == '\0'))) {
            return 0;
        } else if (dir[0] != '/') {
            /* a relative run folder is inside the working directory */
            return 0;
        } else {
            return 1;
        }
    }
}

#endif

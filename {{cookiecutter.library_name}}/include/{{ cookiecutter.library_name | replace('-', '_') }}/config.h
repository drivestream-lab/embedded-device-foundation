#ifndef {{ cookiecutter.library_name | replace('-', '_') | upper }}_CONFIG_H
#define {{ cookiecutter.library_name | replace('-', '_') | upper }}_CONFIG_H

/* Build-time limits. Product budgets belong in consumer ADRs. */
#define {{ cookiecutter.library_name | replace('-', '_') | upper }}_POOL_BYTES 4096u
#define {{ cookiecutter.library_name | replace('-', '_') | upper }}_PORT_BYTES 128u
#define {{ cookiecutter.library_name | replace('-', '_') | upper }}_QUEUE_DEPTH 4u
#define {{ cookiecutter.library_name | replace('-', '_') | upper }}_STOP_BUDGET_MS 1000u
#define {{ cookiecutter.library_name | replace('-', '_') | upper }}_WORKER_SLEEP_MS 10u

#endif

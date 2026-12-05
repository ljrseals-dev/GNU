#include "senses/senses.h"

/* Each sense is called independently; no sense calls another. */
int senses_attach(ir_module_t *m, const senses_opts_t *opts) {
    if (!m || !opts) return 1;
    FILE *out = opts->out ? opts->out : stdout;
    int rc = 0;
    if (opts->enable_sight   && sense_sight_run(m, out))   rc = 1;
    if (opts->enable_hearing && sense_hearing_run(m, out)) rc = 1;
    if (opts->enable_touch   && sense_touch_run(m, out))   rc = 1;
    if (opts->enable_smell   && sense_smell_run(m, out))   rc = 1;
    if (opts->enable_taste   && sense_taste_run(m, out))   rc = 1;
    return rc;
}

void senses_detach(void) {}

#include <stdio.h>
#include "senses/senses.h"

/* Runs the IR verifier. Sanitizer checks are aspirational. */
int sense_smell_run(ir_module_t *m, FILE *out) {
    char err[256] = "";
    if (ir_verify_module(m, err, sizeof err)) {
        fprintf(stderr, "smell: %s\n", err);
        return 1;
    }
    fprintf(out, "smell: ok\n");
    return 0;
}

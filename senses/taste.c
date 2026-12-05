#include <stdlib.h>
#include <stdio.h>
#include "senses/senses.h"

/* Taste compares executors, which needs source files and a toolchain, so it
 * delegates to tests/taste/run.sh. It does not read m. */
int sense_taste_run(ir_module_t *m, FILE *out) {
    (void)m;
    fflush(out);
    return system("sh tests/taste/run.sh") == 0 ? 0 : 1;
}

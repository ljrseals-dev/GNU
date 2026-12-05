#ifndef SENSES_H
#define SENSES_H
#include <stdio.h>
#include "ir/module.h"

typedef struct {
    int enable_sight;
    int enable_hearing;
    int enable_touch;
    int enable_smell;
    int enable_taste;
    FILE *out;
} senses_opts_t;

/* Runs each enabled sense once over m. Never modifies m.
 * Returns 0 on success, nonzero if any enabled sense reported a failure. */
int senses_attach(ir_module_t *m, const senses_opts_t *opts);

/* No-op. Senses hold no state and never own the IR; the caller (mymodular) frees it. */
void senses_detach(void);

int sense_sight_run(ir_module_t *m, FILE *out);
int sense_hearing_run(ir_module_t *m, FILE *out);
int sense_touch_run(ir_module_t *m, FILE *out);
int sense_smell_run(ir_module_t *m, FILE *out);
int sense_taste_run(ir_module_t *m, FILE *out);

#endif

#include <stdio.h>
#include "senses/senses.h"

/* Static per-function counts as TSV. No timing, nothing stored. */
int sense_hearing_run(ir_module_t *m, FILE *out) {
    fprintf(out, "function\tblocks\tvregs\tinsns\tcalls\n");
    for (int f = 0; f < m->nfuncs; f++) {
        ir_func_t *fn = m->funcs[f];
        int insns = 0, calls = 0;
        for (int b = 0; b < fn->nblocks; b++) {
            insns += fn->blocks[b]->n;
            for (int i = 0; i < fn->blocks[b]->n; i++)
                if (fn->blocks[b]->ins[i].op == IR_CALL) calls++;
        }
        fprintf(out, "%s\t%d\t%d\t%d\t%d\n", fn->name, fn->nblocks, fn->nvregs, insns, calls);
    }
    return 0;
}

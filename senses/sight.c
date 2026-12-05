#include <stdio.h>
#include "senses/senses.h"

/* Emits one Graphviz DOT graph per function. Read-only. */
int sense_sight_run(ir_module_t *m, FILE *out) {
    for (int f = 0; f < m->nfuncs; f++) {
        ir_func_t *fn = m->funcs[f];
        fprintf(out, "digraph %s {\n  node [shape=box,fontname=monospace];\n", fn->name);
        for (int b = 0; b < fn->nblocks; b++) {
            ir_block_t *blk = fn->blocks[b];
            fprintf(out, "  B%d [label=\"B%d\\n%d insns\"];\n", b, b, blk->n);
            if (blk->n == 0) continue;
            ir_instr_t *t = &blk->ins[blk->n - 1];
            if (t->op == IR_BR)
                fprintf(out, "  B%d -> B%d;\n", b, t->target[0]);
            else if (t->op == IR_BRCOND) {
                fprintf(out, "  B%d -> B%d [label=\"T\"];\n", b, t->target[0]);
                fprintf(out, "  B%d -> B%d [label=\"F\"];\n", b, t->target[1]);
            }
        }
        fprintf(out, "}\n");
    }
    return 0;
}

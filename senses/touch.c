#include <stdio.h>
#include "senses/senses.h"
#ifdef SENSES_HAVE_REGALLOC
#include "ir/analysis.h"
#endif

/* Frame layout implied by the IR: one 8-byte slot per vreg, rounded to 16. */
int sense_touch_run(ir_module_t *m, FILE *out) {
    for (int f = 0; f < m->nfuncs; f++) {
        ir_func_t *fn = m->funcs[f];
        int frame = ((fn->nvregs * 8) + 15) & ~15;
        fprintf(out, "%s: vregs=%d frame_bytes=%d\n", fn->name, fn->nvregs, frame);
#ifdef SENSES_HAVE_REGALLOC
        const ir_regalloc_t *ra = ir_get_regalloc(fn);
        for (int v = 0; v < fn->nvregs; v++) {
            if (ra->assign[v] >= 0) fprintf(out, "  %%%d -> r%d\n", v, ra->assign[v]);
            else                    fprintf(out, "  %%%d -> spill\n", v);
        }
#endif
    }
    return 0;
}

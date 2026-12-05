#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "senses/senses.h"

static char *slurp(const char *path) {
    FILE *f = fopen(path, "rb");
    if (!f) return NULL;
    fseek(f, 0, SEEK_END); long n = ftell(f); fseek(f, 0, SEEK_SET);
    char *b = xmalloc((size_t)n + 1);
    if (fread(b, 1, (size_t)n, f) != (size_t)n) { fclose(f); free(b); return NULL; }
    b[n] = 0; fclose(f); return b;
}

static void usage(void) {
    fprintf(stderr,
        "usage: senses [--sight] [--hearing] [--touch] [--smell] [--taste] file.ir\n"
        "  Reads textual IR (from mymodular --emit-ir). Never modifies it.\n");
}

int main(int argc, char **argv) {
    senses_opts_t o = {0};
    o.out = stdout;
    const char *file = NULL;
    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "--help")) { usage(); return 0; }
        else if (!strcmp(argv[i], "--sight"))   o.enable_sight = 1;
        else if (!strcmp(argv[i], "--hearing")) o.enable_hearing = 1;
        else if (!strcmp(argv[i], "--touch"))   o.enable_touch = 1;
        else if (!strcmp(argv[i], "--smell"))   o.enable_smell = 1;
        else if (!strcmp(argv[i], "--taste"))   o.enable_taste = 1;
        else if (argv[i][0] == '-') { fprintf(stderr, "unknown option: %s\n", argv[i]); return 1; }
        else file = argv[i];
    }
    if (!file && !o.enable_taste) { usage(); return 1; }

    ir_module_t *m = ir_module_new();
    if (file) {
        char *src = slurp(file);
        if (!src) { fprintf(stderr, "cannot read %s\n", file); return 1; }
        char err[256] = "";
        if (ir_parse_module(src, m, err, sizeof err)) { fprintf(stderr, "%s\n", err); free(src); return 1; }
        free(src);
    }
    int rc = senses_attach(m, &o);
    ir_module_free(m);
    return rc;
}

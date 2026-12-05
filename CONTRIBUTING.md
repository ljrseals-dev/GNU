# Contributing

## Adding a sixth sense
Checklist of files to touch:
1. `senses/<name>.c` exporting exactly `int sense_<name>_run(ir_module_t *m, FILE *out);`
2. `senses/senses.h`: add the prototype and an `enable_<name>` field.
3. `senses/senses.c`: add one dispatch line. A sense must not call another sense.
4. `senses/main.c`: add the `--<name>` flag.
5. `Makefile`: add the file to `SENSE_SRCS`.
6. `tests/<name>/`: at least one test.
7. `README.md` and `docs/WIRING.md`: add the sense and its output format; update the status table honestly.

## Coding style
C11, no external dependencies, errors to stderr. Senses read the IR and never modify it. No sense stores or transmits data; output goes only to the stream passed in.

## Tests
Every new sense ships with at least one test under `tests/`. Mark anything not yet run as untested in the README status table.

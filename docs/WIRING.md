# Wiring 5-Senses into mymodular

This guide assumes you have never seen the mymodular source. mymodular is a small modular C compiler: a frontend produces an IR (`ir_module_t`), passes transform it, and backends emit assembly or run it in an interpreter. 5-Senses only reads that IR.

You need two headers from mymodular: `ir/module.h` and `ir/util.h`. The functions used are `ir_print_module`, `ir_verify_module`, `ir_parse_module` and the IR structs.

## Mode 1: Vendoring
1. Copy the `senses/` directory into your mymodular tree.
2. Add `senses/senses.c senses/sight.c senses/hearing.c senses/touch.c senses/smell.c senses/taste.c` to `SRCS` in mymodular's Makefile.
3. In `main.c`, include `senses/senses.h`, fill a `senses_opts_t`, and call `senses_attach(m, &opts)` after the pass pipeline and before emitting code.
4. `senses/taste.c` is required because `senses_attach` calls it; at run time it shells out to `tests/taste/run.sh`, so copy `tests/taste/` too.

## Mode 2: Link-time
Build mymodular's IR files as a static library, then:
```sh
make libsenses.a
cc -o mymodular main.c ... libsenses.a
```
Call `senses_attach(ir_module_t *, const senses_opts_t *)` before the pipeline to inspect the unoptimized IR, or after to inspect the result.

## Mode 3: Standalone
Build `./senses` as its own binary. Produce IR text with mymodular and feed it in:
```sh
./mymodular --emit-ir -O1 program.myc > program.ir
./senses --sight program.ir
```
This mode needs mymodular's `ir_parse_module` (the textual IR parser). If your mymodular build still has the parser stubbed, use Mode 1 or 2.

## Flags
| Flag | Sense | Output format |
|---|---|---|
| `--sight` (mymodular: `--dump-cfg`) | Sight | Graphviz DOT |
| `--hearing` (mymodular: `--stats`, `--dump-stats`) | Hearing | TSV |
| `--touch` | Touch | plain text |
| `--smell` (mymodular: `--verify-each`, `--sanitize`) | Smell | plain text |
| `--taste` | Taste | plain text |

Flags starting with `--` that belong to mymodular are listed for reference only; 5-Senses implements its own flags shown first.

## Failure modes
- **5-Senses absent:** mymodular behaves exactly as before. Nothing in the compiler depends on it.
- **Malformed IR (standalone mode):** the parser reports `ir:LINE: message` on stderr and `./senses` exits with status 1 without printing partial results.
- **Verifier failure (Smell):** reported on stderr; other senses still run if requested.
- **Missing register allocator (Touch):** frame size is estimated from vreg count only.
- **No `dot`, `cc` or `qemu`:** Sight output is still valid DOT text; Taste reports which tool is missing and skips that check.

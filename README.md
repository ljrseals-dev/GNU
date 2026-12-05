# 5-Senses

> Not GNU software. If you found this under a repository named `GNU`, the canonical name is `ljrseals-dev/5-Senses`.

A diagnostic overlay for the `mymodular` compiler family that lets you inspect a compilation through five independent channels.

## What It Is
5-Senses exposes five "senses" over a compilation: Sight (IR and CFG graphs), Hearing (pass-pipeline statistics), Touch (stack frames, spill slots and register assignment), Smell (verifier and sanitizer findings) and Taste (differential testing against the interpreter). Each sense reads the IR or generated assembly and never modifies it, so you can switch any subset on or off without changing what the compiler produces. They matter because small compilers usually offer little visibility into why an optimization or backend produced the code it did.

## Status
This repository was authored without access to a C compiler. Nothing here has been built or run yet.

| Sense | Implemented | Tested | Notes |
|---|---|---|---|
| Sight | Yes (DOT CFG and IR text) | No | Reads `ir_module_t`; relies on `ir_print_module` from mymodular. |
| Hearing | Partial (static IR counts only) | No | Per-pass timings need a hook in mymodular's pass manager; aspirational. |
| Touch | Partial (vreg counts, frame size estimate) | No | Real register assignment needs `ir_get_regalloc`; compiled in only with `-DSENSES_HAVE_REGALLOC`. |
| Smell | Partial (runs `ir_verify_module`) | No | UBSan diagnostics (`--sanitize`) are aspirational; they do not exist in the baseline mymodular. |
| Taste | Yes (shell runner) | No | Needs a working `mymodular`, `cc`, and for AArch64/RISC-V `qemu`. |

## Quick Start
```sh
git clone https://github.com/ljrseals-dev/5-Senses
cd 5-Senses
make
./senses --help
```

## The Five Senses

### Sight
Draws control-flow graphs as Graphviz DOT, one graph per function.
Flag: `--sight`
```sh
./senses --sight program.ir | dot -Tpng -o cfg.png
```
Example output:
```
digraph main {
  node [shape=box,fontname=monospace];
  B0 [label="B0\n6 insns"];
  B0 -> B1 [label="T"];
}
```

### Hearing
Despite the name, this is a static summary, not live pass telemetry or timings.
Prints per-function counts of blocks, vregs, instructions and calls as tab-separated values. It is a static summary, not a timing profile. Nothing is stored; output goes only to the stream you choose.
Flag: `--hearing`
```sh
./senses --hearing program.ir
```
Example output:
```
function	blocks	vregs	insns	calls
main	3	9	21	1
```

### Touch
Reports the frame layout implied by the IR: number of virtual registers, an estimated 8-byte slot frame, and (when built with the register allocator) which vregs are assigned to registers or spilled.
Flag: `--touch`
```sh
./senses --touch program.ir
```
Example output:
```
main: vregs=9 frame_bytes=80
```

### Smell
Runs the IR verifier and reports its findings. Sanitizer (UBSan-style) checks are aspirational.
Flag: `--smell`
```sh
./senses --smell program.ir
```
Example output:
```
smell: ok
```

### Taste
Compares output of the interpreter against native binaries at several optimization levels.
Flag: `--taste` (runs `tests/taste/run.sh`)
```sh
./senses --taste tests/taste/hello.myc
```
Example output:
```
PASS hello -O0
```

## Architecture
5-Senses consumes IR and assembly and never modifies them. It is a diagnostic overlay.

```
source -> frontend -> IR -> passes -> backends
                       |
                       v
                  [5-Senses]
        sight  hearing  touch  smell  taste
```

Each sense is a separate file exporting one function, `sense_<name>_run`. No sense calls another.

## Wiring Guide
See [docs/WIRING.md](docs/WIRING.md). 5-Senses is meant to be vendored into, or linked against, mymodular as a diagnostic companion. It is not a replacement for any part of the compiler.

## Research History
See [docs/HISTORY.md](docs/HISTORY.md) and [docs/RESEARCH.md](docs/RESEARCH.md). The design draws on the 1980s modular compiler tradition (ACK/EM, VPO, ILOC) and on modern observability practice (LLVM `-print-after-all`, `PassInstrumentation`). This is a design lineage, not a claim that 5-Senses is part of, or derived from, LLVM or any of those projects.

## Building
Prerequisites: a C11 compiler, `make`, and the mymodular headers (`ir/module.h`, `ir/util.h`) on the include path. Set `MYMODULAR=/path/to/mymodular` if they are not in `./mymodular`.
```sh
make                 # builds ./senses and libsenses.a
make clean
```
Platform notes: developed for Linux and macOS with a POSIX shell. Windows is untested.

## Testing
`make test` runs the sight, hearing, touch and smell checks against files under `tests/`. `make fuzz` runs the differential fuzzer if present in your mymodular tree.
Caveat: the authoring environment has no C compiler; first build may surface missing includes.

## License
MIT. See [LICENSE](LICENSE).

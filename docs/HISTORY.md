# Research History

This document explains where the design comes from. It is a design lineage, not a historical claim: 5-Senses is not part of LLVM, GCC, ACK, or any other project named here, and uses none of their code.

## Why five senses
Small compilers are easy to write and hard to see into. When an optimization changes the output, a developer has to guess which pass did it and why. 5-Senses gives five separate views so that a bug can be approached from whichever angle is cheapest.

## Lineage 1: 1980s modular compilers
**ACK/EM.** The Amsterdam Compiler Kit used one intermediate code (EM) with many frontends and backends. It contributed the idea that a single IR is the stable contract between stages, which is why 5-Senses can sit at that contract and observe it. Not borrowed: the EM instruction set, its stack-machine model, or its toolchain.

**VPO.** The Very Portable Optimizer applied optimizations on a machine-independent form of the program. It contributed the idea that optimization correctness can be checked at the IR level, independent of target. Not borrowed: its register-transfer representation or its specific optimizations.

**ILOC.** The linear IR used in compiler teaching at Rice University is small enough to read by eye. It contributed the preference for a plain, printable IR. Not borrowed: ILOC syntax or its infinite-register convention.

## Lineage 2: modern pass observability
LLVM provides tools such as `-print-after-all` and, in the new pass manager, `PassInstrumentation` callbacks that let tooling observe passes. 5-Senses borrows only the idea of observing at pass boundaries. No LLVM code, headers or file formats are used.

## Lineage 3: differential testing
The interpreter-versus-native oracle runs the same program through two independent executors and compares output. It catches backend bugs that unit tests miss, such as wrong pointer width or a wrong register assignment, because the two paths share the IR but not the code generator.

## Design decisions
- **Independent senses:** each can be built, tested and removed alone, so a broken sense cannot hide a bug in another.
- **Consume, never modify:** a diagnostic that changes the IR can mask the bug it is meant to show.
- **Plain text and DOT:** existing tools (`dot`, `diff`, `grep`) can read them. No custom format needs a custom viewer.
- **Opt-in, no stored telemetry:** Hearing prints to a stream you choose and keeps nothing.

## Open questions (not yet covered)
- DWARF inspection of generated debug info.
- Live-range visualization for the register allocator.
- Cost-model introspection.
- Per-pass wall-clock timing, which needs a hook in the compiler's pass manager.

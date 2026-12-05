# References

These are cited from memory by title and author; check each before relying on it in a paper.

- **ACK/EM:** A. S. Tanenbaum et al., "A Practical Tool Kit for Making Portable Compilers" (Communications of the ACM, 1983); the repository's brief calls it "A Unix-Based Compiler Kit". Contributed: the single-IR, many-backends structure.
- **VPO:** J. W. Davidson and C. W. Fraser, work on the Very Portable Optimizer (early 1980s). Contributed: IR-level, target-independent optimization.
- **ILOC:** Rice University compiler course notes and the textbook *Engineering a Compiler* (Cooper and Torczon). Contributed: a small, printable linear IR.
- **LLVM PassInstrumentation:** LLVM documentation and `llvm/IR/PassInstrumentation.h`. Contributed: the idea of observing at pass boundaries. No code used.
- **Differential testing:** W. M. McKeeman, "Differential Testing for Software" (Digital Technical Journal, 1998). Contributed: the oracle-comparison model behind Taste.
- **Sanitizers:** K. Serebryany et al., "AddressSanitizer: A Fast Address Sanity Checker" (USENIX ATC, 2012). Contributed: the idea of compile-time instrumentation for runtime checks, behind the aspirational Smell checks.

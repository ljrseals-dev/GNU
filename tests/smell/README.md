# Smell: sanitizer cases (aspirational)

`overflow.myc` and `divzero.myc` are meant to trigger UBSan-style diagnostics once mymodular has a `--sanitize` option.
That option is not in the baseline compiler, so these programs are not run by `make test`.

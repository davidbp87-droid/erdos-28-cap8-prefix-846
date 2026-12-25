# Adversarial verification — Erdős #28 cap-8 prefix

Objections checked 2026-12-25:

1. **Ordered vs unordered.** The problem uses ordered pairs. Both verifiers
   count ordered pairs: Python by direct convolution over `A x A`; C by
   counting, for each `n`, every `a in A` with `n-a in A`. Histogram agrees
   exactly, including the odd counts (1,3,5,7) that only occur at `n=2a`.
2. **Finite set vs infinite basis.** The witness is finite; `r_A(847)=0`.
   Nothing here bears directly on the limsup question beyond exhibiting a
   long finite segment at the first not-yet-ruled-out cap. No solution,
   disproof, or prize claim.
3. **Cap 7 territory.** Borwein–Choi–Chu rule out eventual cap 7; a cap-7
   finite table would risk duplicating their exhaustive search. Cap 8 was
   chosen deliberately. The verifier's cap-7 control fails on this witness
   (156 values attain r=8), as it must.
4. **Search correctness.** The heuristic search is not trusted: the witness
   is verified from `witness.txt` alone by two independent implementations.
   Search non-exhaustiveness only limits maximality claims, which are not made.
5. **Novelty.** Dated searches (OEIS A066062/A066063 incl. b-file range,
   Zenodo/DataCite, Erdős Problem a Day submissions incl. 2026-12-24,
   December 2026 claims) found no explicit cap-8 prefix table. Wording is
   "explicit construction", not "record", to survive a missed prior table.
6. **Negative controls.** Cap 7, extension to 847, deleting 0, and deleting 1
   are all detected as failures by `verify.py`. Clean-copy `./run.sh` passes.

# Erdős #28 — explicit cap-8 finite prefix to 846 (partial)

**Status: finite partial result only.** Erdős Problem #28 (Erdős–Turán,
prize $500) asks whether every asymptotic additive basis of order 2 has
unbounded ordered representation function
`r_A(n) = #{(a,b) in A x A : a+b=n}`. This package does **not** solve it,
does not disprove it, and is **not prize-eligible**. A complete solution
would require proving `limsup r_A(n) = infinity` for every such basis, or
exhibiting an infinite basis with bounded `r_A`.

## Result

The explicit 70-element set in `witness.txt` (largest element 829) satisfies

    1 <= r_A(n) <= 8   for every n in [0, 846],

with representation-count histogram over `n=0..846`:

| r | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| count | 3 | 261 | 10 | 208 | 14 | 173 | 22 | 156 |

The first failure after the prefix is `r_A(847)=0` for this finite set.
Cap 8 is the first cap not ruled out for an infinite basis by
Borwein–Choi–Chu's result that the representation function cannot
eventually be bounded by 7 (limsup at least 8). No maximality or record
claim is made for 846; the construction is heuristic, the verification exact.

Witness:
`0,1,2,3,4,5,6,7,9,11,13,16,19,23,24,28,33,36,40,48,54,60,66,74,79,82,94,104,112,122,136,150,164,166,175,189,204,215,231,252,263,271,315,332,343,354,377,412,423,448,467,485,506,528,537,550,572,586,611,622,633,648,669,690,700,744,762,780,804,829`

## Prior state / novelty checks (25 December 2026)

- Erdős Problem a Day board (regenerated 2026-12-23) lists #28 OPEN, prize
  $500. Its 2026-12-24 verified submission on #28 improves constants in
  Li–Zhang-type logarithmic-density criteria for eventual `r<=5` / `r<=7`;
  it does not settle #28 and contains no cap-8 prefix table.
- December 2026 claim (Astronage, 4 Dec 2026, Hexagon): a thin asymptotic
  basis with `1<=r_S(n)<=C log n/log log n` eventually. The bound still
  tends to infinity, so #28 remains open; this supersedes older `O(log n)`
  upper-bound framing.
- OEIS A066062 counts finite additive 2-bases of `[0,n]` (b-file table
  `n=0..65`, Martin Fuller) and A066063 gives the smallest size of such a
  basis. Neither tracks capped ordered representation counts.
- Searches on 2026-12-25 of Zenodo/DataCite and the web for Erdős #28 /
  Erdős–Turán finite capped-basis prefix tables found no explicit cap-8
  prefix construction. This is a dated search result, not proof of absence;
  if an earlier explicit cap-8 prefix at least this long exists, this should
  be read as an independent explicit construction.

## Method

`search.c` is a heuristic sequential backtracking search deciding membership
of `x=0,1,2,...` in order, maintaining ordered counts and pruning any choice
that would force `r[n]=0` finally or `r[n]>8`. Branch order uses a penalty
score plus a density prior `p ~ 1.18/sqrt(x+1)` and seeded noise. The witness
was recovered with:

    cc -O2 -o search search.c -lm
    nice -n 10 ./search 10000 30000000 3 5 20

Seeds 1–16 at the same budget gave good prefixes
773,727,846,758,745,745,735,846,701,734,734,739,780,809,727,716.
The search is **not exhaustive** and proves no upper bound on prefix length.

## Verification

    ./run.sh

runs `verify.py` (literal ordered convolution in Python, histogram,
negative controls) and `alt_verify.c` (independent C implementation counting,
for each `n`, the `a in A` with `n-a in A`). Both agree: size 70, no bad
`n<=846`, `r(847)=0`, histogram above. Negative controls in `verify.py`
must fail and do: cap 7, extending to 847, removing 0, removing 1.
See `ADVERSARIAL.md` and `results.json`.

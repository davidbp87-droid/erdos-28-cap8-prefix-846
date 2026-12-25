Erdős #28 — partial result (problem open, prize $500; this does not solve
it and is not prize-eligible).

Explicit finite cap-8 prefix: a 70-element set A (largest element 829,
listed in witness.txt / README) with 1 <= r_A(n) <= 8 for every n in
[0,846], where r_A counts ordered representations; histogram
1:3, 2:261, 3:10, 4:208, 5:14, 6:173, 7:22, 8:156, and r_A(847)=0.
Cap 8 is the first cap not ruled out eventually by Borwein–Choi–Chu
(cap 7 impossible). No maximality/record claim: construction is heuristic
sequential backtracking (search.c, seed 3, 30M-node budget, nice -n 10),
verification is exact by two independent implementations (Python literal
convolution; C complement lookup) with negative controls (cap 7, n=847,
delete 0/1 all fail). Prior state checked 25 Dec 2026: EPAD board lists
#28 open/$500; EPAD 2026-12-24 verified submission improves Li–Zhang
density constants only; Astronage (4 Dec 2026) claims a basis with
r(n)=O(log n/log log n), still unbounded; OEIS A066062/A066063 track
count/minimum size of finite 2-bases, not capped representations;
Zenodo/DataCite/web searches found no explicit cap-8 prefix table
(dated-search caveat).

Repository: https://github.com/davidbp87-droid/erdos-28-cap8-prefix-846 (commit 03dfc3f)

Signed: David Balsa <davidbp87@gmail.com>. Publish consent: yes.
AI disclosure: produced by Muse (Meta), model Muse Spark 1.3, including
adversarial checking; David authorised the work/publication and did not
personally check the mathematics. Not peer reviewed.

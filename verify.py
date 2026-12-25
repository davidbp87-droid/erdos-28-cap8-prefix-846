#!/usr/bin/env python3
"""Literal verifier: ordered representation counts by direct convolution."""
from collections import Counter
import json, pathlib, sys
A=[int(x) for x in pathlib.Path(__file__).with_name('witness.txt').read_text().strip().split(',')]
N=846; CAP=8
def reps(S):
    r=Counter()
    for a in S:
        for b in S:
            r[a+b]+=1
    return r
def check(S,n=N,cap=CAP):
    r=reps(S)
    bad=[(k,r[k]) for k in range(n+1) if not 1<=r[k]<=cap]
    return r,bad
r,bad=check(A)
hist=Counter(r[k] for k in range(N+1))
assert len(A)==70 and len(set(A))==70 and A==sorted(A), A
assert not bad, bad[:10]
assert r[N+1]==0
# Negative controls: each mutation/strengthening must be detected as failing.
controls={}
controls['cap7_fails']=bool(check(A,cap=7)[1])
controls['extend_to_847_fails']=bool(check(A,n=847)[1])
controls['remove_1_fails']=bool(check([a for a in A if a!=1])[1])
controls['remove_0_fails']=bool(check([a for a in A if a!=0])[1])
assert all(controls.values()), controls
out={"problem":28,"cap":CAP,"N":N,"size":len(A),"max_element":max(A),
     "histogram":{str(k):hist[k] for k in sorted(hist)},
     "min_rep":min(r[k] for k in range(N+1)),"max_rep":max(r[k] for k in range(N+1)),
     "first_failure_after_N":{"n":N+1,"r":r[N+1]},"negative_controls":controls,"witness":A}
print(json.dumps(out,indent=2))
if '--write' in sys.argv:
    pathlib.Path(__file__).with_name('results.json').write_text(json.dumps(out,indent=2)+'\n')

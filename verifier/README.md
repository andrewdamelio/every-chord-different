# Reproducing the finite results in *Scales in which every chord is distinct*

Requires Python 3.8+ and a C++17 compiler (`c++` on PATH, or set the `CXX` environment variable). No packages or network access needed.

```sh
python3 verify.py                         # quick audit; typically a few seconds
python3 verify.py --witnesses-only        # no compiler needed
python3 verify.py --case 3 13 --timeout 0 # complete the largest triad case
python3 verify.py --case 4 12 --timeout 0 # complete the largest tetrad case
python3 verify.py --strict-case 13 --timeout 0
python3 verify.py --full --timeout 0 --jobs 3 --json reproduced.json
```

The quick audit checks all 20 examples in Tables 1 and 2 and all nine musical variety counts in Table 3 and proves the reported minima in the ranges k=3, n=3–8 and k=4, n=4–9. It also reproduces the strict index-2 results through n=8. The full audit includes every reported minimum and each strict index-2 case in Section 7. `--timeout` is per attempted modulus, and a timed-out case is **not** counted as proved. Exit codes: 0 exact for all requested cases, 1 contradiction, 2 invalid command line, 3 incomplete. CPU use and memory multiply with `--jobs`; lower it if other work is running.

## What counts as evidence

- **Admissibility (upper bound).** Python enumerates every k-subset of each example. The signature of a chord is the lexicographically smallest sorted pitch-class set obtained by shifting one note to zero. This matches exactly under transposition, without grouping inversions. The routine rejects the first repeated signature. For strict index-2 cases it independently checks the ordered difference counts as well.
- **Inadmissibility (lower bound).** For each claimed minimum, all smaller moduli are either ruled out by counting or exhaustively searched. Writing e = gcd(k,m)-1 for the number of nonzero shifts of order dividing k, the necessary count is n(n−1) ≤ (k−1)(m−1)+e. In strict mode e=0. The output distinguishes these analytic exclusions from exhaustive ones.
- **Independent check.** The quick and full drivers compare the compiled search with a plain Python enumeration of scales for both chord sizes, both overlap modes, moduli through 12 and scale sizes through 6. This is a regression check, not a proof of the entire implementation.
- These programs verify finite instances, **not** novelty, priority, asymptotics or the correctness of an external search implementation. The search log is reproducible computational evidence, not an independently checkable UNSAT certificate. No theorem beyond the finite data is claimed from the code.

## Why the exhaustive search is complete

For each nonzero shift t, an overlap of fewer than k points cannot create a pair of distinct translated chords. At exactly k points the sole possible chord is the overlap itself, and it is safe exactly when that overlap is translation-invariant. A nonempty invariant set is a union of orbits, so the order of t must divide k. With more than k overlapping points not every k-subset can be invariant: their intersections isolate each point, so invariance of every k-subset would imply a fixed point of nonzero translation. Thus the incremental overlap rule is an equivalent test for every prefix, and a bad prefix cannot become good upon adding points.

Every scale can be rotated so that its smallest cyclic gap g starts at 0, giving the first two points 0 and g. Reflecting across that edge if needed ensures the second gap is no larger than the wraparound gap. This covers every scale up to translation and reflection, including ties. The DFS enforces both inequalities, tries all feasible next points, and discards a candidate only when its immediate addition already fails the prefix test. The skip when too few candidates remain follows because adding more points cannot fix a bad prefix. Folded difference counts store r(t)=r(−t) once; at the half-turn a pair contributes two to the same count. The exceptional overlap check examines t only since the test at −t is its translated counterpart.

## Files

- `cases.json`: the paper’s claimed witnesses and strict-index-2 minima.
- `music-cases.json`: the paper’s musical-scale data and expected variety counts.
- `verify.py`: independent witness validation, analytical bounds, regression and exhaustive-run driver.
- `search.cpp`: standalone exhaustive search. For one modulus: `c++ -O3 -std=c++17 search.cpp -o search && ./search 3 7 23`. Add `strict` as the final argument to enforce the ordinary multiplicity cap without the coset exception.
- `quick-results.json`: results from a local quick audit. The timing is specific to that run.

## Changes in v1.1

Fixed `--timeout 0`: it now means no time limit, as documented. In v1 it was passed to Python as a zero-second timeout, so every exhaustive search was reported as a timeout (never as an exclusion, so no false result was possible). The search program and inputs are unchanged.

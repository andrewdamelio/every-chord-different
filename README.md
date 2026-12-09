# Scales where every chord is different

Code and verification for three integer sequences about scales in m-tone equal
temperament where no chord is a transposition of another.

## Sequences

**a_3(n)**: smallest m such that some n-element subset of Z/mZ has all its
3-element subsets pairwise inequivalent under translation (every triad has a
different shape).

| n | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 | 12 | 13 |
|---|---|---|---|---|---|---|---|----|----|----|----|
| a_3(n) | 3 | 6 | 11 | 18 | 24 | 30 | 37 | 48 | 60 | 74 | 84 |

**a_4(n)**: the same for 4-note chords.

| n | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 | 12 |
|---|---|---|---|---|---|---|----|----|----|
| a_4(n) | 4 | 8 | 11 | 15 | 20 | 24 | 32 | 40 | 48 |

**Strict modular 2-Golomb rulers**: smallest m such that Z/mZ contains an
n-element set in which every nonzero difference occurs at most twice (Gupta and
O'Bryant, arXiv:2605.14229, Open Problem 6, g = 2).

| n | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 | 12 | 13 |
|---|---|---|---|---|---|---|---|----|----|----|----|
| m | 4 | 7 | 11 | 18 | 24 | 31 | 37 | 50 | 60 | 74 | 84 |

This differs from a_3(n) only at n = 3, 4, 8, 10, where the extremal
triad-distinct sets contain a coset {x, x+m/3, x+2m/3}.

## Files

| File | What it does |
|---|---|
| `triad_unique_search.c` | Exhaustive search for a_3(n) |
| `kchord_search.c` | Exhaustive search for a_3(n) and a_4(n) |
| `modular_golomb_search.c` | Exhaustive search for minimal modular g-Golomb rulers |
| `verify.py` | Quick independent check of one example set per a_3 term |
| `verifier/` | Independent verification package v1.1 for the paper (also as `chord-verifier-v1.1.zip`) |

SHA-256 of `verifier/chord-verifier-v1.1.zip`:
`1841f6bbd96437ca3a924f0cfb7fd26e2f584c1bec1c54a757b9cfa2e8d49795`

## Run

```
gcc -O3 -o triad_unique_search triad_unique_search.c
./triad_unique_search 10 3 60          # finds a_3(10) = 48

gcc -O3 -o kchord_search kchord_search.c
./kchord_search 4 10 4 40              # finds a_4(10) = 32

gcc -O3 -o modular_golomb_search modular_golomb_search.c
./modular_golomb_search 2 10           # finds m = 50

python3 verify.py
```

Full reproduction with the independent verifier (Python 3.8+, C++17 compiler):

```
cd verifier
python3 verify.py                                      # quick audit, about a second
python3 verify.py --case 3 13 --timeout 0 --jobs 2     # 13-note triad case, a few minutes
python3 verify.py --full --timeout 0 --jobs 3 --json reproduced.json
```

`--timeout 0` means no time limit. A timed-out search is never counted as an exclusion.

## Checking a set

A one-line Python test that a set S in Z/mZ is triad-distinct:

```python
from itertools import combinations
from math import comb
def ok(S, m): return len({min((b-a, c-b, m-c+a), (c-b, m-c+a, b-a), (m-c+a, b-a, c-b)) for a, b, c in combinations(sorted(S), 3)}) == comb(len(S), 3)
```

## Notes

- A set is triad-distinct iff every nonzero difference occurs at most twice,
  except that when 3 divides m the differences +-m/3 may occur three times
  (from a coset {x, x+m/3, x+2m/3}).
- Bounds: n(n-1)/2 <= a_3(n) <= n^2 - n + 1 (upper bound when n-1 is a prime
  power), and a_k(n) ~ n^2/(k-1) for fixed k via Bose quotient constructions.

Paper: "Scales in which every chord is distinct" (in preparation).

Andrew D'Amelio, Dec 2026

# Scales where every chord is different

a(n) = smallest m such that some n-element subset of Z/mZ has all of its
3-element subsets pairwise inequivalent under translation.

In music terms: the fewest equal divisions of the octave that allow an
n-note scale in which no triad is a transposition of another.

| n | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 | 12 | 13 |
|---|---|---|---|---|---|---|---|----|----|----|----|
| a(n) | 3 | 6 | 11 | 18 | 24 | 30 | 37 | 48 | 60 | 74 | 84 |

### Modular 2-Golomb rulers (strict version)

Smallest m such that Z/mZ contains an n-element set in which every nonzero
difference occurs at most twice (Gupta and O'Bryant, arXiv:2605.14229, Open
Problem 6, g = 2):

| n | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 | 12 | 13 |
|---|---|---|---|---|---|---|---|----|----|----|----|
| m | 4 | 7 | 11 | 18 | 24 | 31 | 37 | 50 | 60 | 74 | 84 |

This differs from a(n) only at n = 3, 4, 8, 10, where the extremal
triad-distinct sets contain a coset {x, x+m/3, x+2m/3}.

## Files

- `triad_unique_search.c`: exhaustive search that proves each term (method in the file header)
- `verify.py`: independent check of one example set per term
- `modular_golomb_search.c`: exhaustive search for minimal modular g-Golomb rulers (`./modular_golomb_search 2 10` finds m = 50)

## Run

```
gcc -O3 -o triad_unique_search triad_unique_search.c
./triad_unique_search 10 3 60     # finds a(10) = 48
python3 verify.py
```

Times on one core: n <= 11 runs in seconds, n = 12 in about a minute
(m = 72..74), and n = 13 in roughly 20 to 30 minutes in total for m = 75..84.

## Notes

- A set qualifies iff every nonzero difference occurs at most twice, except
  that when 3 divides m the differences +-m/3 may occur three times (from a
  coset {x, x+m/3, x+2m/3}). For 3 not dividing m these are cyclic
  difference packings with lambda = 2.
- Bounds: a(n) >= n(n-1)/2, and a(n) <= n^2 - n + 1 when n-1 is a prime power.

Andrew D'Amelio, Dec 2026

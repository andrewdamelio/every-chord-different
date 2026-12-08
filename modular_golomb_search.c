/*
 * modular_golomb_search.c
 *
 * Smallest m such that Z/mZ contains an n-element modular g-Golomb ruler:
 * a set in which every nonzero difference a - b (mod m) occurs at most g times.
 * (Gupta and O'Bryant, arXiv:2605.14229, Open Problem 6.)
 *
 * g = 2, n = 3..13: 4, 7, 11, 18, 24, 31, 37, 50, 60, 74, 84
 * (n <= 11 by this program; n = 12, 13 follow from a_3(n) = 74, 84 in
 * triad_unique_search.c, whose extremal sets have every difference <= 2 times.)
 *
 * Author: Andrew D'Amelio, Dec 2026
 *
 * Build:  gcc -O3 -o modular_golomb_search modular_golomb_search.c
 * Usage:  ./modular_golomb_search g n        e.g. ./modular_golomb_search 2 10
 *
 * Exhaustive search for m = n, n+1, ...; prints the first m with a solution.
 * WLOG (rotation) the smallest cyclic gap runs from 0 to s[1], so every later
 * gap, including the wrap-around gap, is >= s[1].
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int m, N, G, s[64], k, cnt[4096];

static int rec(int lo) {
    if (k == N) return 1;
    int g1 = s[1];
    for (int x = lo; x <= m - g1 * (N - k); x++) {
        int ok = 1, i;
        for (i = 0; i < k; i++) {
            int d = (x - s[i]) % m, e = (m - d) % m;
            cnt[d]++; cnt[e]++;
            if (cnt[d] > G || cnt[e] > G) { ok = 0; i++; break; }
        }
        if (ok) { s[k++] = x; if (rec(x + g1)) return 1; k--; }
        for (int j = 0; j < i; j++) {
            int d = (x - s[j]) % m, e = (m - d) % m;
            cnt[d]--; cnt[e]--;
        }
    }
    return 0;
}

int main(int argc, char **argv) {
    if (argc != 3) { fprintf(stderr, "usage: %s g n\n", argv[0]); return 1; }
    G = atoi(argv[1]); N = atoi(argv[2]);
    if (G < 1 || N < 2 || N > 60) { fprintf(stderr, "need g >= 1, 2 <= n <= 60\n"); return 1; }
    for (m = N; m < 4096; m++) {
        int found = 0;
        for (int g1 = 1; g1 * N <= m && !found; g1++) {
            memset(cnt, 0, sizeof cnt);
            s[0] = 0; s[1] = g1; k = 2;
            int d = g1, e = m - g1;
            cnt[d]++; cnt[e]++;
            if (cnt[d] <= G && cnt[e] <= G && rec(2 * g1)) found = 1;
        }
        if (found) {
            printf("g=%d n=%d m=%d :", G, N, m);
            for (int i = 0; i < N; i++) printf(" %d", s[i]);
            printf("\n");
            return 0;
        }
    }
    return 1;
}

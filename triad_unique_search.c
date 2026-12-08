/*
 * triad_unique_search.c
 *
 * Computes a(n) = smallest m such that some n-element subset of Z/mZ has all
 * of its 3-element subsets pairwise inequivalent under translation.
 * (Music: fewest equal divisions of the octave allowing an n-note scale in
 * which no triad is a transposition of another.)
 *
 * Known terms, a(3)..a(13): 3, 6, 11, 18, 24, 30, 37, 48, 60, 74, 84
 *
 * Author: Andrew D'Amelio, Dec 08 2026
 *
 * Build:  gcc -O3 -o triad_unique_search triad_unique_search.c
 * Usage:  ./triad_unique_search n m_min m_max
 *         Tests m = m_min..m_max in order, prints "none" for each m with no
 *         valid n-set, and stops at the first m that has one, printing it.
 *         Example: ./triad_unique_search 10 3 60   ->  ... m=48 FOUND
 *
 * Method: exhaustive depth-first search, so a "none" line is a proof that no
 * valid set exists for that m.
 *   - Translation: the set is rotated so that its smallest cyclic gap is the
 *     gap from 0 to s[1]; every later gap, including the wrap-around gap,
 *     is then >= s[1].
 *   - Reflection: x -> -x maps valid sets to valid sets and reverses the gap
 *     order, so WLOG the second gap is <= the wrap-around gap.
 *   - Forward checking: for each partial set, keep the list of later
 *     positions that could still be added without a repeated triad shape;
 *     backtrack when fewer remain than are needed.
 * A triad's translation class is stored as its lexicographically smallest
 * rotation of cyclic gaps (g0, g1); the third gap is m - g0 - g1.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXM 160

static int m, N, s[64], k;
static unsigned char used[MAXM * MAXM];
static int stamp[MAXM * MAXM], st;
static long long nodes;

/* translation class of the triad {a,b,c}, a<b<c, in Z/mZ */
static inline int cls(int a, int b, int c) {
    int g0 = b - a, g1 = c - b, g2 = m - c + a, x = g0, y = g1;
    if (g1 < x || (g1 == x && g2 < y)) { x = g1; y = g2; }
    if (g2 < x || (g2 == x && g0 < y)) { x = g2; y = g0; }
    return x * m + y;
}

/* can y be added to s[0..k-1] without repeating a triad class? */
static inline int compat(int y) {
    st++;
    for (int i = 0; i < k; i++)
        for (int j = i + 1; j < k; j++) {
            int c = cls(s[i], s[j], y);
            if (used[c] || stamp[c] == st) return 0;
            stamp[c] = st;
        }
    return 1;
}

static int rec(const int *cand, int nc) {
    nodes++;
    if (k == N) return 1;
    int need = N - k;
    if (nc < need) return 0;
    int g = s[1];
    int hi = (k >= 3) ? m - (s[2] - s[1]) : m - g;
    int buf[MAXM * MAXM / 2];
    int *nx = malloc(sizeof(int) * (nc + 1));
    for (int ci = 0; ci < nc; ci++) {
        int x = cand[ci];
        if (nc - ci < need || x > hi) break;
        if (need == 1) {
            if (k == 2 && m - x < x - s[1]) continue;
            s[k++] = x; free(nx); return 1;
        }
        int nb = 0;
        for (int i = 0; i < k; i++)
            for (int j = i + 1; j < k; j++) {
                int c = cls(s[i], s[j], x);
                used[c] = 1; buf[nb++] = c;
            }
        s[k++] = x;
        int hi2 = (k >= 3) ? m - (s[2] - s[1]) : m - g;
        int nn = 0;
        for (int cj = ci + 1; cj < nc; cj++) {
            int y = cand[cj];
            if (y - x < g) continue;
            if (y > hi2) break;
            if (compat(y)) nx[nn++] = y;
        }
        if (nn >= need - 1 && rec(nx, nn)) { free(nx); return 1; }
        k--;
        for (int t = 0; t < nb; t++) used[buf[t]] = 0;
    }
    free(nx);
    return 0;
}

int main(int argc, char **argv) {
    if (argc != 4) {
        fprintf(stderr, "usage: %s n m_min m_max\n", argv[0]);
        return 1;
    }
    N = atoi(argv[1]);
    int m0 = atoi(argv[2]), m1 = atoi(argv[3]);
    if (N < 3 || N > 60 || m1 >= MAXM) {
        fprintf(stderr, "need 3 <= n <= 60 and m_max < %d\n", MAXM);
        return 1;
    }
    for (m = m0; m <= m1; m++) {
        int found = 0;
        nodes = 0;
        for (int g = 1; g * N <= m && !found; g++) {
            memset(used, 0, sizeof used);
            s[0] = 0; s[1] = g; k = 2;
            int cand[MAXM], nc = 0;
            for (int y = 2 * g; y <= m - g; y++)
                if (compat(y)) cand[nc++] = y;
            if (rec(cand, nc)) found = 1;
        }
        printf("n=%d m=%d %s nodes=%lld", N, m, found ? "FOUND" : "none", nodes);
        if (found) {
            printf(" :");
            for (int i = 0; i < N; i++) printf(" %d", s[i]);
        }
        printf("\n");
        fflush(stdout);
        if (found) break;
    }
    return 0;
}

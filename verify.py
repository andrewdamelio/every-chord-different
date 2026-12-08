"""Independently check the example sets: every triad must have a distinct
translation class in Z/mZ. Pure Python, no dependencies.

Author: Andrew D'Amelio, Dec 08 2026
"""
from itertools import combinations

EXAMPLES = {
    3: (3, [0, 1, 2]),
    4: (6, [0, 1, 2, 4]),
    5: (11, [0, 1, 2, 4, 7]),
    6: (18, [0, 1, 2, 4, 7, 12]),
    7: (24, [0, 1, 2, 4, 7, 15, 19]),
    8: (30, [0, 1, 2, 4, 8, 11, 16, 21]),
    9: (37, [0, 1, 3, 7, 17, 24, 25, 29, 35]),
    10: (48, [0, 1, 2, 4, 10, 14, 17, 22, 28, 33]),
    11: (60, [0, 1, 2, 4, 9, 14, 27, 30, 41, 45, 52]),
    12: (74, [0, 1, 2, 4, 17, 27, 37, 49, 56, 61, 67, 70]),
    13: (84, [0, 1, 2, 4, 12, 20, 25, 31, 35, 38, 47, 64, 79]),
}


def ok(S, m):
    seen = set()
    for a, b, c in combinations(sorted(S), 3):
        g = (b - a, c - b, m - c + a)
        key = min(g, g[1:] + g[:1], g[2:] + g[:2])
        if key in seen:
            return False
        seen.add(key)
    return True


if __name__ == "__main__":
    for n, (m, S) in EXAMPLES.items():
        assert len(S) == n
        print(f"n={n:2d} m={m:3d} {'OK' if ok(S, m) else 'FAIL'}")

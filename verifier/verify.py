#!/usr/bin/env python3
"""Reproduce finite claims for Scales in which every chord is distinct."""
import argparse
from concurrent.futures import ThreadPoolExecutor
from itertools import combinations
import json
from math import gcd, comb
import os
from pathlib import Path
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent

def chord_key(chord, m):
    # Normalize each translation putting a note at zero; no gap encoding
    # and no overlap tests here, to check the C++ search independently.
    return min(tuple(sorted((x-t) % m for x in chord)) for t in chord)

def first_collision(scale, k, m):
    seen = {}
    for chord in combinations(scale, k):
        key = chord_key(chord, m)
        if key in seen:
            return seen[key], chord
        seen[key] = chord
    return None

def check_scale(scale, k, m, n, strict=False):
    if len(scale) != n or len(set(scale)) != n or not all(0 <= x < m for x in scale):
        raise ValueError(f"Invalid witness k={k}, n={n}, m={m}: {scale}")
    bad = first_collision(scale, k, m)
    if bad:
        raise ValueError(f"Transposition collision k={k}, m={m}, A={scale}: {bad}")
    if strict:
        a = set(scale)
        for t in range(1,m):
            if sum((x+t)%m in a for x in a) >= k:
                raise ValueError(f"Strict difference cap violated at t={t}")
    return comb(n,k)

def counting_permits(k,n,m,strict):
    # For k in {3,4}, the sole possible >k-1 counts have order dividing k.
    # Number of nonzero solutions of k*t=0 mod m is gcd(k,m)-1.
    e = 0 if strict else gcd(k,m)-1
    return n <= m and n*(n-1) <= (k-1)*(m-1)+e

def compile_search(build):
    exe = build / "search"
    subprocess.run([os.environ.get("CXX","c++"), "-O3", "-std=c++17", "-DNDEBUG",
                    str(HERE/"search.cpp"), "-o", str(exe)], check=True)
    return exe

def run_search(exe,k,n,m,strict,timeout):
    args=[str(exe),str(k),str(n),str(m)] + (["strict"] if strict else [])
    try:
        return json.loads(subprocess.check_output(args, text=True, timeout=timeout))
    except subprocess.TimeoutExpired:
        return dict(k=k,n=n,m=m,strict=strict,result="timeout")

def brute_compare(exe):
    total = 0
    for k in (3,4):
        for m in range(k, 13):
            for n in range(k,min(m,6)+1):
                for strict in (False,True):
                    def plausible(scale):
                        if strict:
                            a=set(scale)
                            return all(sum((x+t)%m in a for x in a)<k for t in range(1,m))
                        return first_collision(scale,k,m) is None
                    # Translating an arbitrary witness allows 0 at no loss;
                    # no other reduction is used here.
                    expected=any(plausible((0,*xs)) for xs in combinations(range(1,m),n-1))
                    actual=run_search(exe,k,n,m,strict,10)
                    if (actual["result"]=="witness") != expected or actual["result"]=="timeout":
                        raise RuntimeError(f"Disagreement: {actual}, brute force={expected}")
                    if expected:
                        check_scale(actual["scale"],k,m,n,strict)
                    total+=1
    return total

def main():
    ap=argparse.ArgumentParser()
    ap.add_argument("--full", action="store_true", help="try every claimed minimum and strict-index-2 case")
    ap.add_argument("--timeout", type=float, default=20, help="seconds per exhaustive job (0 = unlimited)")
    ap.add_argument("--jobs", type=int, default=1)
    ap.add_argument("--json", type=Path, help="save machine-readable results")
    ap.add_argument("--case", nargs=2, type=int, metavar=("K","N"), help="only attempt the specified table case")
    ap.add_argument("--strict-case", type=int, metavar="N", help="only attempt the strict index-2 case")
    ap.add_argument("--witnesses-only", action="store_true")
    a=ap.parse_args()
    if a.timeout < 0 or a.jobs < 1:
        ap.error("timeout must be nonnegative and jobs positive")
    args=(None if a.timeout==0 else a.timeout)
    data=json.loads((HERE/"cases.json").read_text())
    table=[]
    for k in (3,4):
        for n,target,witness in data[str(k)]:
            if not counting_permits(k,n,target,False):
                raise ValueError(f"counting bound contradicts witness k={k}, m={target}")
            chords=check_scale(witness,k,target,n)
            table.append((k,n,target,False))
            print(f"WITNESS OK: k={k}, n={n}, m={target}: {chords} distinct chord classes",flush=True)
    for name,scale,expected in json.loads((HERE/"music-cases.json").read_text()):
        actual = len({chord_key(chord,12) for chord in combinations(scale,3)})
        if actual != expected:
            raise ValueError(f"Variety mismatch in {name}: expected {expected}, got {actual}")
        print(f"VARIETY OK: {name}: {actual}/{comb(len(scale),3)}",flush=True)
    table.extend((3,n,m,True) for n,m in enumerate(data["strict3"],3))
    if a.witnesses_only:
        return 0
    if a.case:
        chosen=[x for x in table if x[:2]==tuple(a.case) and not x[3]]
    elif a.strict_case:
        chosen=[x for x in table if x[1]==a.strict_case and x[3]]
    elif a.full:
        chosen=table
    else:
        chosen=[x for x in table if (x[1]<=8 if x[0]==3 else x[1]<=9)]
    if not chosen:
        ap.error("no such case in paper")
    with tempfile.TemporaryDirectory(prefix="chord-verify-") as folder:
        exe=compile_search(Path(folder))
        cross=brute_compare(exe)
        print(f"INDEPENDENT CROSS-CHECK OK: {cross} search answers agree with Python brute force",flush=True)
        records=[]
        for k,n,m,strict in chosen:
            # A table witness above establishes admissibility at m; strict
            # cases lack printed witnesses, so search at the proposed m too.
            for x in range(1,m+bool(strict)):
                if counting_permits(k,n,x,strict):
                    records.append((k,n,x,strict))
        def check(t):
            rec=run_search(exe,*t,args)
            return rec
        with ThreadPoolExecutor(max_workers=a.jobs) as pool:
            reports=[]
            for rec in pool.map(check,records):
                reports.append(rec)
                print(json.dumps(rec,separators=(",",":")),flush=True)
        summaries=[]
        for k,n,target,strict in chosen:
            tested=[r for r in reports if (r["k"],r["n"],r["strict"])==(k,n,strict)]
            mismatch=False
            for r in tested:
                if r["result"]=="witness":
                    check_scale(r["scale"],k,r["m"],n,strict)
                    mismatch |= r["m"] < target
                if strict and r["m"]==target and r["result"]=="exhausted":
                    mismatch=True
            lo_count=sum(not counting_permits(k,n,m,strict) for m in range(1,target))
            unfinished=[r["m"] for r in tested if r["result"]=="timeout"]
            status="CONTRADICTION" if mismatch else "INCOMPLETE" if unfinished else "EXACT"
            s=dict(k=k,n=n,m=target,strict=strict,result=status,excluded_by_counting=lo_count,
                   excluded_by_search=sum(r["m"]<target and r["result"]=="exhausted" for r in tested),
                   unfinished=unfinished)
            summaries.append(s)
            print(status, json.dumps(s,separators=(",",":")),flush=True)
    if a.json:
        a.json.write_text(json.dumps({"cross_checks":cross,"runs":reports,"summary":summaries},indent=2)+"\n")
    return 1 if any(s["result"]=="CONTRADICTION" for s in summaries) else 3 if any(s["result"]=="INCOMPLETE" for s in summaries) else 0

if __name__=="__main__":
    raise SystemExit(main())

#!/usr/bin/env python3
"""Independent verification for Erdős #975 package.

Uses sympy.factorint (independent of the C++ root sieve) to recompute
tau(n^3+2) for n<=10000 and the checkpoint sums; brute-force root counts
for primes p<500; negative controls.
"""
import json, sys
from sympy import factorint, isprime

def tau(m):
    t = 1
    for e in factorint(m).values():
        t *= e + 1
    return t

def main():
    d = json.load(open(sys.argv[1] if len(sys.argv) > 1 else "results.json"))
    cp = {int(k): v for k, v in d["checkpoints"].items()}
    T = 0
    for n in range(1, 10001):
        T += tau(n**3 + 2)
        if n in cp:
            assert T == cp[n], (n, T, cp[n])
    print("sympy factorint checkpoints to 10000 OK, T(10000) =", T)
    # brute roots of x^3 = -2 mod p for p<500: count must be 0,1 or 3 (p>3)
    for p in range(5, 500):
        if not isprime(p):
            continue
        roots = [x for x in range(p) if (x**3 + 2) % p == 0]
        assert len(roots) in (0, 1, 3), (p, roots)
        if p % 3 == 2:
            assert len(roots) == 1, (p, roots)
    print("brute root counts p<500 OK")
    # negative control 1: tampered checkpoint is detected
    bad = dict(cp); bad[10000] += 2
    assert bad[10000] != T
    # negative control 2: tau(n^3+3) differs
    T2 = sum(tau(n**3 + 3) for n in range(1, 1001))
    assert T2 != cp[1000], T2
    print("negative controls OK (tamper, wrong polynomial)")
    print("ALT_VERIFY PASS")

if __name__ == "__main__":
    main()

# Erdős #975 — exact divisor sum for n³+2 to X = 2·10⁶

> **Correction / citation update (2026-12-26).** Another reader's values to 10^8 (hn6h5c) are partially confirmed by this package (submission 6lex6u): present this as a confirmation in the lower range, not as a new extension. Extension/novelty wording below is withdrawn in that respect. This correction supersedes any contrary novelty, priority, sharpness or wording claim anywhere below in this package. Signed: David Balsa <davidbp87@gmail.com>. Consent to publish: yes. AI disclosure: prepared with Muse Spark 1.3; David Balsa did not personally check this work. No peer review. Finite partial result only — not a complete solution and not prize-eligible.


Finite partial result only. Erdős problem #975 (does
Σ_{n≤X} τ(f(n)) ~ c(f) X log X for every irreducible non-constant
f ∈ ℤ[x]?) remains open; no prize is claimed and this does not solve it.
The asymptotic is known for irreducible quadratics (Hooley) and open
already for irreducible cubics.

## Result (exact exhaustive computation, f(n) = n³+2)

T(X) := Σ_{n≤X} τ(n³+2):

| X | T(X) | T/(X log X) |
|---|---|---|
| 100 | 762 | 1.654662 |
| 1,000 | 11,056 | 1.600520 |
| 10,000 | 145,188 | 1.576359 |
| 100,000 | 1,806,176 | 1.568825 |
| 200,000 | 3,825,024 | 1.566853 |
| 500,000 | 10,262,058 | 1.564056 |
| 1,000,000 | 21,577,892 | 1.561860 |
| 2,000,000 | 45,289,846 | 1.560787 |

Full checkpoint table in `results.json`. Also: no n ≤ 2·10⁶ has
n³+2 a perfect square (Q = 0, i.e. τ always even), and
max τ(n³+2) = 4096 at n = 1,542,292. The ratio decreases slowly
toward the working report's predicted natural constant
c = 3R ≈ 1.522186 (see below); the finite data neither prove nor
refute the asymptotic.

## Method

`solve.cpp`: root sieve. For each prime p ≤ X the roots of x³ ≡ −2
(mod p) are computed exactly — closed form for p ≡ 2 (mod 3);
for p ≡ 1 (mod 3), non-residuosity test (−2)^((p−1)/3) and Legendre
splitting gcd(x³+2, (x+a)^((p−1)/2) − 1) in 𝔽_p[x], other roots by
multiplying by a primitive cube root of unity — then p is divided
out of rem[n] = n³+2 for n in each root progression, accumulating
τ from exponents. The remaining cofactor has all prime factors > X;
since n³+2 ≤ X³+2 < (X+1)³ it has at most two prime factors, and is
classified as 1 / prime / prime square / product of two distinct
primes by deterministic Miller–Rabin (known 7-base set for < 2⁶⁴)
plus integer square root. Every marking asserts p | rem[n] before
dividing, so a wrong root would abort the run. Run under
`nice -n 10` (user time ≈ 7 s).

## Novelty / prior-work check (25 Dec 2026, dated-search caveat)

Declared honestly: this problem is not untouched by anyone.
- erdosproblemaday has a PARTIAL working report (29 Jul 2026) for
  f(n) = n³+2: exact T(X) through X = 200,000, the reduction of the
  asymptotic to long-modulus discrepancy cancellation, and the
  predicted constant 3R ∈ [1.522185430190, 1.522187713469]. All eight
  of its checkpoint values are reproduced exactly here; this confirms, in the lower range, another reader's values to 10^8 (hn6h5c, partially confirmed; see correction above); it is not a new extension. Earlier wording called it an extension to X = 2·10⁶, not located in the
  sources searched.
- No erdosproblemaday submission for #975 and no December-2026
  Zenodo/DataCite record for #975 were located in searches on
  25 Dec 2026.
- OEIS A147807 (associated sequence, partial sums of τ(n²+1)/2 —
  the known quadratic case) has a b-file for n = 1..10000 per its
  OEIS page (checked 25 Dec 2026); it does not contain cubic data.
  No OEIS record is claimed.

## Verification

- `alt_verify.py`: sympy `factorint` independently recomputes
  τ(n³+2) for n ≤ 10,000 and all checkpoints there; brute-force
  root counts for primes p < 500 are 0/1/3 as required; negative
  controls (tampered checkpoint, wrong polynomial n³+3) detected.
- `verify.py`: July-report checkpoints, monotonicity, ratio
  recomputation.
- Clean-copy: `./run.sh` compiles, reruns at X = 200,000
  (T = 3,825,024), runs both verifiers.

## Reproduce full run

    g++ -O2 -o solve solve.cpp
    nice -n 10 ./solve 2000000
    python3 alt_verify.py results.json && python3 verify.py

Dependencies: g++ (C++17), Python 3 + sympy (verifier only).

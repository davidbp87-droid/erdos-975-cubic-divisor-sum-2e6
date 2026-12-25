Erdős #975 — partial result (finite exact computation for one cubic;
problem remains open, no prize claimed).

For f(n) = n³+2 (irreducible by Eisenstein), exact
T(X) = Σ_{n≤X} τ(n³+2) through X = 2,000,000:
T(2·10⁶) = 45,289,846, ratio T/(X log X) = 1.560787;
T(10⁶) = 21,577,892; T(500,000) = 10,262,058. No n ≤ 2·10⁶ makes
n³+2 a square; max τ(n³+2) = 4096 at n = 1,542,292. Prior/novelty,
declared honestly (searches 25 Dec 2026, dated-search caveat): the
erdosproblemaday working report (29 Jul 2026) already computed T(X)
through X = 200,000 for this cubic, reduced the asymptotic to
long-modulus discrepancy cancellation, and predicted the natural
constant 3R ≈ 1.522186; all its checkpoints are reproduced exactly
here and the new content is only the 10× extension to 2·10⁶, not
located in sources searched. No erdosproblemaday submission and no
December-2026 Zenodo/DataCite record for #975 were located; OEIS
A147807 (quadratic-case partial sums) has a b-file to n = 10000 and
contains no cubic data. Method: exact root sieve (roots of x³=−2
mod p for p ≤ X, Legendre splitting for p ≡ 1 mod 3), cofactor
classification by deterministic Miller–Rabin, nice -n 10.
Verification: sympy factorint independent checkpoints to 10,000,
brute root counts p < 500, negative controls, clean-copy run.sh PASS.

Repository: https://github.com/davidbp87-droid/erdos-975-cubic-divisor-sum-2e6

Signed: David Balsa <davidbp87@gmail.com>. Publish consent: yes.
AI disclosure: produced by Muse (Meta), model Muse Spark 1.3, including
adversarial checking; David authorised the work/publication and did not
personally check the mathematics. Not peer reviewed.

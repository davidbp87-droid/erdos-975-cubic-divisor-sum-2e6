# Adversarial check — Erdős #975

Objections considered and disposition:

1. **Wrong roots mod p** (splitting gcd bug): every marking asserts
   p | rem[n] before dividing; a spurious root aborts. A *missing*
   root would leave p in the cofactor, which is then classified by
   Miller–Rabin/square test — could silently miscount τ. Mitigation:
   root counts are 0/1/3 by construction (p≡2 mod 3: unique closed
   form, verified by the divisibility assert on its progression;
   p≡1 mod 3: residuosity test decides 0 vs 3, and the three roots
   are r, rω, rω² distinct). Brute-force root counts for p<500
   checked in alt_verify.py. All eight July-report checkpoints to
   200,000 reproduced exactly — a missing-root bug at any p≤200,000
   would almost surely break these.
2. **Cofactor with ≥3 prime factors**: impossible — factors > X
   (all p≤X divided out), three of them multiply to ≥(X+1)³ > X³+2
   ≥ n³+2. Prime-square case requires the root to be prime
   (asserted); product-of-two-distinct-primes is the only remaining
   composite non-square case.
3. **Miller–Rabin false prime**: deterministic 7-base set valid for
   all < 2⁶⁴; values ≤ (2·10⁶)³+2 < 2⁶³. Not probabilistic here.
4. **Overflow**: rem[n] ≤ 8·10¹⁸+2 < 2⁶³; mulmod uses __uint128_t.
   τ fits in 32 bits (max observed 4096).
5. **Novelty overclaim**: July working report already had T to
   200,000 and the predicted constant; README/SUBMISSION declare
   this and claim only the 10× extension, with dated-search caveat.
   No Dec-2026 submission/Zenodo for #975 located 25 Dec 2026;
   OEIS A147807 b-file (n≤10000, quadratic case) checked.
6. **Asymptotic implication**: none claimed. Ratio 1.560787 at
   2·10⁶ vs predicted 1.522186 is finite data only.

Outcome class: PARTIAL (finite exact computation), problem open.

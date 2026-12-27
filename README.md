# Erdős #1191 ($1000) — critical-envelope Golomb profile extended to n ≤ 721

**Outcome: finite PARTIAL result only.** Λ_n(1) = 1/ln 2 for all n ≤ 721,
extending n ≤ 700 (EPAD rfgytn VERIFIED 22 Dec 2026) and the author's
same-day n ≤ 714 package (erdos-1191-envelope-714, published, send
prepared). This does **not** resolve either asymptotic question in
Erdős #1191 and is **not** a prize claim, although #1191 carries $1000.

Author: David Balsa <davidbp87@gmail.com>. Consent: yes, David authorised
the work, publication and submission. Produced with Muse (Meta), model
Muse Spark 1.3, with adversarial self-review. David has not personally
checked the mathematics. Not human peer reviewed.

## Problem and profile
Erdős #1191 (erdosproblems.com/1191, $1000, open): infinite Sidon sets,
liminf density questions (i)/(ii) as in the n≤714 package. Following the
EPAD working report (2026-07-28) reduction, for Golomb rulers
0=b_0<...<b_n, Λ_n(1)=min max_{1≤k≤n} b_k/(k² ln(2k)) ≥ 1/ln2, equality
iff b_k ≤ k²·log₂(2k) for all k≤n. Reduction not re-derived here.

## Result
`witness.txt`: 722 marks b_0..b_721, b_721=5,448,932, all pairwise
differences distinct, b_k ≤ k²·log₂(2k) for every k≤721 (slack 0 at k=1,
next 5.0 at k=2). Hence Λ_n(1)=1/ln2 for n≤721. n=722 in envelope is
neither found nor excluded.
Found by beam search (`beam.cpp`, nice -n 10): greedy Mian–Chowla prefix
to k=450, beam width 30, first 12 admissible choices/state,
score=b_k/env(k)+2.5·(forbidden density in (b_k,env(k+30)]), seed 33;
checkpointed each step (`search.log`, DEAD at k=722 for that beam —
heuristic failure, not exclusion). A wider run (start 500,width 40,R=10,
alpha 3,seed 21) died at k=710 (`search_run1_dead710.log`).

## Novelty check (2026-12-27, before computing)
EPAD #1191: own n≤700 VERIFIED 22Dec; DerFredy exact ρ_22..ρ_29 VERIFIED
(different quadratic profile). Zenodo/DataCite Dec-2026: Voskresenskii
25465346 (21Dec) asymptotic bounds, no finite envelope extension.
OEIS A005282 b-file n=1..10000 and Links tables 25000/100000, A025582
shifted greedy (EPAD #340 review 25Dec confirms b-file/Links extents);
greedy leaves envelope first at k=680 (corrected 2026-12-27, see below).
No envelope ruler beyond 714 located.
Dated negative search, not a priority proof. Prior work declared above.

## Correction (2026-12-27, EPAD review 4meh2k)
EPAD review `4meh2k` (2026-12-27) VERIFIED the 722-mark witness and
Λ_n(1)=1/ln2 for n≤721, and corrected one side remark: the greedy
(Mian–Chowla/Sidon, b_0=0) ruler leaves the envelope first at k=680,
not k=681 as originally stated here. Independently recomputed here
(`greedy_check.c`, wired into `run.sh`; cross-checked with a second
implementation): b_679=4,797,762 is inside (envelope 4,798,177.137,
slack 415.137), b_680=4,819,300 is outside (envelope 4,813,302.369,
excess 5,997.631), and b_681=4,823,436 is inside again — so 680 is the
first exit. The witness, the n≤721 claim and all other statements are
unchanged.

## Verification (adversarial, second implementation, negative controls)
- `verify.py`: 722 marks increasing, 260,281 pairwise differences
  distinct; envelope 80-digit mpmath + exact integer 2^{b_k}≤(2k)^{k²}
  on 25 tightest k≥2; negative controls (duplicate-difference and
  envelope-violation detectors) — `ALL OK`.
- `alt_verify.py` (second implementation): all 261,003 pairwise sums
  b_i+b_j (i≤j) distinct (Sidon form); envelope 60-digit Decimal logs.
- `greedy_check.c`: recomputes the greedy ruler from b_0=0 (exact
  forbidden-set marking, prefix control 0,1,3,7,12,20,30, explicit
  distinct-difference re-check) and asserts first envelope exit at
  k=680 with b_679=4,797,762 inside and b_680=4,819,300 outside
  (`greedy_check.log`).
- Clean-copy run of `./run.sh`: see `clean_test.log`. SHA256SUMS included.

## Caveats
Finite computation only; both asymptotic questions open; witness
heuristic, not optimal in any other sense; envelope profile/reduction
from EPAD working report.

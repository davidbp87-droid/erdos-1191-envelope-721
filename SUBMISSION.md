# Submission — Erdős #1191 ($1000), finite partial: envelope profile to n ≤ 721
Repository: https://github.com/davidbp87-droid/erdos-1191-envelope-721
CLAIM (partial, finite only; neither asymptotic question resolved, no prize claim): Golomb ruler 0=b_0<...<b_721, b_721=5,448,932, b_k≤k²·log₂(2k) all k≤721, so Λ_n(1)=1/ln2 for n≤721 (EPAD working-report profile). Extends author's n≤700 (EPAD rfgytn VERIFIED 22Dec2026) and same-day n≤714 package. Witness, beam code/logs, two independent verifiers (differences + Sidon sums, 80/60-digit envelope, exact integer tightest, negative controls), clean-copy PASS in repo. Novelty checked 2026-12-27 before computing (OEIS A005282/A025582 b-files/Links, Zenodo/DataCite Dec-2026, EPAD): no envelope ruler beyond 714 located; DerFredy ρ-ladder / Voskresenskii asymptotic are different, declared.
Signed: David Balsa <davidbp87@gmail.com>
Consent: yes — David Balsa authorised this work, publication and submission.
AI disclosure: produced with Muse (Meta), model Muse Spark 1.3.
David Balsa has not personally checked the mathematics.
Not human peer reviewed.
Correction 2026-12-27 (EPAD review 4meh2k, VERIFIED): the greedy ruler leaves the envelope first at k=680, not 681 as originally stated in the README novelty note. Independently recomputed (greedy_check.c in repo, run by run.sh): b_679=4797762 inside (env 4798177.137), b_680=4819300 outside (env 4813302.369), b_681=4823436 inside again. Witness and n<=721 claim unchanged.

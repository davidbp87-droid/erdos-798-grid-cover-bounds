# Erdős Problem #798: explicit grid covers — t(11) ≤ 10 and t(12) ≤ 10

## Claim (finite partial advance; not a solution of #798, no prize claim)

Let t(m) be the minimum number of points of the m×m grid
{0,…,m−1}² such that the lines determined by pairs of chosen points
cover every grid point (Erdős–Purdy; Erdős Problem #798 with n=m).

Explicit covers are given showing

**t(11) ≤ 10** and **t(12) ≤ 10**

(witness files `witness798_m11_t10.json`, `witness798_m12_t10.json`),
together with an 8-point cover of the 10×10 grid
(`witness798_m10_t8.json`, reproducing the known t(10)=8 upper bound).

No exact value t(11) or t(12) is claimed. Correction (2026-12-27,
after the Erdős Problem a Day review zmc93j): an earlier version
asserted t(11) ≥ t(10) = 8 "by monotonicity"; that does not follow,
because a cover of the bigger grid can use points outside the
smaller one, so no such lower bound is claimed here. Searches for
8- or 9-point covers of the 11×11 grid (heuristic, MILP, SAT,
MaxSAT) were inconclusive at packaging time.

## Prior work (declared honestly)

- Erdős–Purdy proved t(n) ≫ n^{2/3}; Alon (1991) proved
  t(n) ≪ n^{2/3} log n, resolving t(n)=o(n). The asymptotic problem is
  solved; exact small values are the finite question here.
- OEIS A116446 records a(n)=t(n+1): a(0..9)=1,4,4,4,6,6,7,8,8,8
  (b-file checked 2026-12-26; a(7)–a(9) from Rob Pratt, 2015). Thus
  t(10)=8 was known; no a(10) or a(11) term was in OEIS. The bounds
  recorded on A116446 (Mathar: a(n) ≤ 3+A018805(⌊(n+1)/2⌋), i.e.
  a(10) ≤ 22; Pratt's counting lower bound) are far from 10.
- Dec-2026: an OpenAgentSwarms Lean formalization of the Erdős–Purdy
  lower bound (n² ≤ 169·t(n)³) was located and is declared; it gives
  no exact small values. Erdős Problem a Day page for #798 (checked
  2026-12-26) showed no submission. No Dec-2026 Zenodo claim of exact
  t(11)/t(12) values was located; absence is not proof none exists.

## Novelty check (2026-12-26)

OEIS A116446 entry, b-file and Links/comments; OEIS A018805 (for the
Mathar bound); erdosproblemaday.com/problem/798; erdosproblems.com/798
statement via search; Zenodo/DataCite and web search for Erdős 798
exact values December 2026.

## How found / how to check

Covers were found by simulated annealing (`heur798.c`: random swaps
minimizing uncovered grid points; compile `gcc -O2 -o heur798 heur798.c -lm`,
run e.g. `nice -n 10 ./heur798 11 10 30 11`).

Independent verification (pure stdlib):

    nice -n 10 python3 verify.py
    # PASS witness798_m10_t8.json: m=10 t=8 covers all 100 points
    # PASS witness798_m11_t10.json: m=11 t=10 covers all 121 points
    # PASS witness798_m12_t10.json: m=12 t=10 covers all 144 points
    # PASS negative control rejected: 3 points on 4x4

(Removing the first point of each witness leaves 83/100, 111/121 and
126/144 points covered respectively — printed as controls.)

## Disclosure

Prepared with AI assistance (Muse (Meta) Spark 1.3). David Balsa
authorized this work and did not personally check the mathematics.
Not peer reviewed.

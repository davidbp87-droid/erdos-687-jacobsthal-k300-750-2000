# Erdős #687 ($1000) — finite Jacobsthal covering lower bounds at k=300, 750, 2000

Finite partial result only; the asymptotic questions of #687
(estimates for Y(x), in particular Y(x)=o(x^2) / Y(x) << x^(1+o(1)))
remain open. Nothing here is prize-eligible.

## Claim
Let h(k) be Jacobsthal's function on the primorial of the first k primes
(h(k)-1 = longest interval coverable by one residue class modulo each of
the first k primes; Y(p_k)=h(k)-1 in the notation of #687).
Explicit residue certificates in `data/` prove:

- h(300) >= 8421   (Y(1987) >= 8420)
- h(750) >= 26601  (Y(5693) >= 26600)
- h(2000) >= 94501 (Y(17389) >= 94500)

Certificate format: header `k L 0`, then k lines `p r`: every integer
x in [0,L) satisfies x = r (mod p) for at least one line.

## Novelty / prior work (checked 2026-12-27)
OEIS A048670 b-file gives exact h(k) only to k=71 (Weeks 2026, exact
65..71); A058989 is the companion Y sequence. EPAD Dec-2026 verified
benchmarks are k=100 (h>=2070, Azi Zenodo 10.5281/zenodo.25309609,
unchecked there), 150 (>=3580), 200 (>=5318), 500 (>=17394),
1000 (>=41062), 1229 (>=52392) (XP3R1MENT sv9prm; Martini s7zyxv).
Zenodo/DataCite and EPAD searches on 2026-12-27 located no value for
k=300, 750 or 2000; this is a negative search, not a priority proof,
and no record is claimed. Attempts in this session to beat the
k=100/150/200 benchmarks (best uncovered 2/5/8 at the benchmark
lengths) and a kissat LNS run (UNKNOWN) found nothing and are not
claimed.

## Strength context (reviewer verdict, 2026-12-27)
The three certificates were verified by the Erdős Problem a Day
reviewers (submission xxke3j, https://erdosproblemaday.com/submission/xxke3j),
who noted they are "probably not strong": relative to the largest
prime p_k, the k=300 and k=750 bounds sit below the published bounds
at k=200 and k=500, so a longer search should improve them. In
h(k)/p_k terms: k=200, 5318/1223 = 4.348, versus k=300 here,
8421/1987 = 4.238; k=500, 17394/3571 = 4.871, versus k=750 here,
26601/5693 = 4.673; k=2000 here gives 94501/17389 = 5.434, with no
strength or record claim made for any of the three. A brief further
search on 2026-12-27 (nice -n 10, 75 s each, targets L=8600 at k=300
and L=27200 at k=750, initialised from these certificates) left
19 and 16 positions uncovered respectively, so no improved bound
is claimed; the certificates and bounds above are unchanged.

## Method
Own C search (`code/hunt687b.c`, `code/hunt687c.c`): randomised greedy
ascending primes with the largest sixth reserved for holes, then focused
simulated annealing / PAWS-weighted variant, nice -n 10, checkpointed
best residues. The three certificates were found with seeds
3006 (k=300, L=8420), 7506 (k=750, L=26600), 20006 (k=2000, L=94500);
the latter two were already covered by the greedy initialisation.
Search code is untrusted: only the certificates matter.

## Verification
`./run.sh` compiles the search code and runs `code/verify.py`, an
independent Python verifier with two routes (sieve marking and direct
per-position search), prime-list/residue validation, and negative
controls (dropped prime, wrong k, out-of-range residue, flipped
mod-2 residue — all correctly rejected). SHA256SUMS included.

## Authorship / disclosure
Signed: David Balsa <davidbp87@gmail.com>. Consent: yes.
AI disclosure: produced with Muse (Meta) Spark 1.3; David authorised
the work and did not personally check the mathematics/code.
No peer review.

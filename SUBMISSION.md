# Submission — Erdős #687 finite partial (not complete, not prize-eligible)

Claim: explicit residue certificates proving h(300)>=8421,
h(750)>=26601, h(2000)>=94501 for Jacobsthal's primorial function
h(k)=Y(p_k)+1, i.e. Y(1987)>=8420, Y(5693)>=26600, Y(17389)>=94500.
The asymptotic #687 questions remain open.

Prior work declared: OEIS A048670 exact to k=71 (Weeks 2026);
EPAD Dec-2026 benchmarks k=100/150/200/500/1000/1229 (Azi Zenodo
25309609; XP3R1MENT sv9prm; Martini s7zyxv). Novelty checked
2026-12-27 (OEIS incl. b-file, Zenodo/DataCite, EPAD): no k=300/750/2000
value located; negative search, no priority/record claim.

Strength context (reviewer verdict 2026-12-27, submission xxke3j,
https://erdosproblemaday.com/submission/xxke3j): the certificates
are verified but probably not strong — relative to the largest
prime, h(300)/1987 = 4.238 sits below the published h(200)/1223 =
4.348 and h(750)/5693 = 4.673 below the published h(500)/3571 =
4.871, so a longer search should improve them; h(2000)/17389 =
5.434 carries no strength/record claim either. A brief 2026-12-27
search (75 s each, L=8600/27200) found no certified improvement;
bounds unchanged.

Verification: code/verify.py two independent routes + negative
controls, ./run.sh PASS, SHA256SUMS. Search code untrusted.

Signed: David Balsa <davidbp87@gmail.com>
Consent to submit: yes.
AI disclosure: Muse (Meta) Spark 1.3 produced this work; David
authorised it and did not personally check it. No peer review.

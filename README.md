# Erdős #744 — exact f_4(n) for n<=8 (finite partial)

f_k(n) is the minimal m such that some n-vertex k-critical graph
(chi=k, every proper subgraph (k-1)-colourable) becomes bipartite
after deleting m edges. Erdős–Hajnal–Szemerédi asked whether
f_4(n)>>log n; Rödl–Tuza (1985) disproved this: f_k(n)=C(k-1,2) for
large n, so f_4(n)=3 eventually. This package computes the exact
small values by exhaustive labelled enumeration.

## Result (exact, exhaustive)

  n     : 4   5            6  7  8
  f_4(n): 2   undefined    3  3  3

(undefined at n=5 because no 4-critical graph on 5 vertices exists;
the enumeration confirms this.) Labelled 4-critical counts and
witnesses are printed by the program / in results.txt.

Method (`compute.c`): every labelled graph on n<=8 vertices with
minimum degree>=3 is tested for: not 3-colourable; every single-edge
deletion 3-colourable (with minimum degree>=1 this implies every
proper subgraph is 3-colourable: a proper subgraph missing a vertex
v lies in G-e for e incident to v, and a proper spanning subgraph
misses an edge); bipartite-deletion number = minimum over all
bipartitions of within-part edges. No solver is involved.

## Prior work / novelty

Chen–Erdős–Gyárfás–Schelp showed the only (B+2-edge) 4-critical graph
is K4 and gave (B+matching-3) 4-critical graphs for every n>=7
(see Kostochka–Reiniger, Eur. J. Combin. 46 (2015) 89-94, which also
proves >=2n-3 edges for (B+3) 4-critical graphs); together with the
odd wheel at n=6 this already implies f_4(n)=3 for all n>=6 and
f_4(4)=2. The contribution here is the independent exhaustive
verification for n<=8, including non-existence at n=5 and labelled
counts, in one reproducible program. No OEIS sequence for f_4(n) and
no Zenodo/Erdős Problem a Day record with this table was located
(checked 2026-12-26).

## Reproduce

  gcc -O2 -fopenmp -o compute compute.c && for n in 4 5 6 7 8; do ./compute $n; done
  python3 verify.py    # independent Python brute force n<=6 +
                       # witness checks + negative controls

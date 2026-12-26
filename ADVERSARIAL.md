# Adversarial checks — #744

- Second implementation: `verify.py` (pure Python, definitions only)
  brute-forces n<=6: f_4(4)=2, no 4-critical graph at n=5,
  f_4(6)=3. Passed. (C program additionally covers n=7,8.)
- Criticality reduction audited: edge-deletion 3-colourability plus
  minimum degree>=1 implies every proper subgraph 3-colourable
  (argument in README/compute.c). Minimum degree>=3 is necessary for
  4-critical graphs, so the degree filter discards no witness; the
  edge-count filter is only 2e>=3n, implied by minimum degree>=3.
- Witnesses rechecked in verify.py (chi=4, critical, deletion number).
- Negative controls: K4 minus an edge is 3-colourable (not critical);
  odd wheel W6 needs 3 deletions, not 2; K4+isolated vertex is not
  4-critical. All rejected as required.
- Literature implication (Chen et al. via Kostochka–Reiniger) declared
  in README; no novelty claimed for the values beyond exhaustive
  verification/counts.
- Novelty rechecked 2026-12-26: OEIS/Zenodo/EPAD as in README.

#!/usr/bin/env python3
"""Independent verification (second implementation) for publish-744:
pure-Python brute force over labelled graphs n<=6 from the definitions,
witness checks, negative controls."""
import itertools

def colourable(n, edges, k, skip=None):
    E = [e for e in edges if e != skip]
    return any(all(col[u] != col[v] for u, v in E)
               for col in itertools.product(range(k), repeat=n))

def is_4critical(n, edges):
    deg = [0]*n
    for u, v in edges: deg[u] += 1; deg[v] += 1
    if min(deg) < 1: return False
    if colourable(n, edges, 3): return False
    return all(colourable(n, edges, 3, skip=e) for e in edges)

def deletion_number(n, edges):
    return min(sum(1 for u, v in edges if ((part>>u)&1) == ((part>>v)&1))
               for part in range(1 << n))

def brute_f4(n):
    all_e = list(itertools.combinations(range(n), 2))
    best, count = None, 0
    for mask in range(1 << len(all_e)):
        edges = [all_e[i] for i in range(len(all_e)) if mask >> i & 1]
        deg = [0]*n
        for u, v in edges: deg[u] += 1; deg[v] += 1
        if min(deg) < 3: continue
        if not is_4critical(n, edges): continue
        count += 1
        d = deletion_number(n, edges)
        best = d if best is None else min(best, d)
    return best, count

def main():
    assert brute_f4(4) == (2, 1); print('f_4(4)=2, count 1  OK')
    assert brute_f4(5) == (None, 0); print('n=5: no 4-critical graph  OK')
    b, c = brute_f4(6)
    assert b == 3; print(f'f_4(6)=3, labelled count {c}  OK')
    wheel6 = [(0,i) for i in range(1,6)] + [(1,2),(2,3),(3,4),(4,5),(5,1)]
    assert is_4critical(6, wheel6) and deletion_number(6, wheel6) == 3
    print('odd wheel W6: 4-critical, deletion number 3  OK')
    # negative controls
    k4 = list(itertools.combinations(range(4), 2))
    assert not is_4critical(4, k4[:-1])          # K4-e is 3-colourable
    assert not is_4critical(5, k4)               # K4 + isolated vertex
    assert deletion_number(6, wheel6) != 2       # W6 is not B+2
    print('negative controls rejected  OK')
    print('ALL CHECKS PASSED')

if __name__ == '__main__':
    main()

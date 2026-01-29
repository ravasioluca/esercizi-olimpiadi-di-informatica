#!/usr/bin/env python3
import sys
import numpy

def solve(t):
    input()

    N, M, K, A, B = map(int, input().strip().split())

    X, Y = map(list, zip(*[map(int, input().strip().split()) for _ in range(K)]))

    terr = numpy.zeros(shape=(N, M), dtype=int)

    for x, y in zip(X, Y):
        terr[x][y] += 1
    
    min_trees = K
    for ar in range(N - A + 1):
        for ac in range(M - B + 1):
            count = 0
            for row in terr[ar:ar+A]:
                count += sum(row[ac:ac+B])
            if count < min_trees:
                min_trees = count


    print(f"Case #{t}: {min_trees}")


T = int(input().strip())

for t in range(1, T+1):
    solve(t)

sys.stdout.close()

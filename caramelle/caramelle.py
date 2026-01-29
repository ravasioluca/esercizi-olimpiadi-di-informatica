#! /usr/bin/env python3
import sys

def mcm(*args):
    result = 1
    args = list(args)
    num = 2
    while num <= max(args + [1]):
        found = False
        for i in range(len(args)):
            if args[i] % num == 0:
                if not found:
                    result *= num
                    found = True
                args[i] /= num
        
        args = list(filter(lambda x: x != 1, args))

        if not found:
            num += 1
    return result

def solve(t):
    input()
    N = int(input().strip())
    V = list(map(int, input().strip().split()))
    print(f"Case #{t}: {mcm(*V)}")


T = int(input().strip())

for t in range(1, T+1):
    solve(t)

sys.stdout.close()

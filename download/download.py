import sys

def solve(t):
    input()

    N, F, C = map(int, input().strip().split())
    filmati = N // F
    canzoni = (N % F) // C

    print(f"Case #{t}: {filmati} {canzoni}")


T = int(input().strip())

for t in range(1, T+1):
    solve(t)

sys.stdout.close()
import sys

def solve(t):
    input()  # prima riga vuota
    N,M = map(int,input().strip().split())
    I = []
    F = []
    for i in range(N):
        I.append(input().strip())
    for i in range(N):
        F.append(input().strip())
     
    min_row = N-1; max_row = 0
    min_col = M-1; max_col = 0
    found = False
    r = 0
    for LI, LF in zip(I, F):
        if LI != LF:
            c = 0
            for CI, CF in zip(LI, LF):
                if CI != CF:
                    found = True
                    min_row = r if r < min_row else min_row
                    max_row = r if r > max_row else max_row

                    min_col = c if c < min_col else min_col
                    max_col = c if c > max_col else max_col
                c += 1
        r += 1
    
    if found:
        area = (max_row - min_row + 1) * (max_col - min_col + 1)
    else:
        area = 0

    print(f"Case #{t}: {area}")


T = int(input().strip())

for t in range(1, T+1):
    solve(t)

sys.stdout.close()

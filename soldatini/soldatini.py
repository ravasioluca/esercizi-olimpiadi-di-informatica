import sys

def solve(t):
    input()
    N = int(input().strip())
    S = list(map(int, input().strip()))

    Mem = []
    last = None

    for c in S:
        if c == last:
            Mem[-1][1] += 1
        else:
            Mem.append([c, 1])
        
        last = c
    
    max_g = max(list(map(lambda x: x[1],filter(lambda x: x[0], Mem))) + [0])
    if 0 in S:
        max_g += 1

    lastlast = (None, None)
    last = (None, None)
    for e in Mem:
        if e[0] == 1:
            type = "S"
            if last[0] == "1W" and lastlast[0] =="S":
                size = lastlast[1] + e[1] + 1
                if size > max_g:
                    max_g = size
        else: #if e[0] == 0
            if e[1] == 1:
                type = "1W"
            else:
                type = "MW"
        lastlast = last
        last = (type, e[1])



    print(f"Case #{t}: {max_g}")


T = int(input().strip())

for t in range(1, T+1):
    solve(t)

sys.stdout.close()
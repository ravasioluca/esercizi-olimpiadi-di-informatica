import sys

def solve(t):
    input()
    K = int(input().strip())
    arr = list(map(int, input().strip().split()))

    risposta = arr[0] + 2*arr[1] + 3*arr[2] + 4*arr[3]
    
    for val, usc in enumerate(arr[:-1]):
        while usc > 0 and K > 0:
            risposta += 4 - val -1
            usc -= 1; K -= 1
        if K == 0:
            break
        
    print(f"Case #{t}: {risposta}")


T = int(input().strip())

for t in range(1, T+1):
    solve(t)

sys.stdout.close()


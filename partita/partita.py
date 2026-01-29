import sys
unvisited = []
tentativi = []

def simulate(pos, sol, N, R, lvl):
    unvisited[pos] = False
    tentativi[pos] = lvl
    #print([pos, sol, N, R])
    if sol - N > 0:
        #print("REACHED!")
        return 0
    else: #(pos, val)
        all = list(enumerate(R))
        Rreach = list(filter(lambda x: sol - x[0] > 0 and x[1] > 0, all))

        if len(Rreach) == 0:
            return -1
        else:
            #print(Rreach)
            min = None
            for Rpos, Rval in Rreach:
                if not unvisited[Rpos] and tentativi[Rpos] < lvl+1:
                    continue
                                              #!!!!      !
                args = [pos, sol - Rpos + pos + Rval, N-Rpos, R, lvl+1]
                args[-2][0] = 0
                
                sim = simulate(*args)

                if sim == -1:
                    continue

                if min == None:
                    min = sim
                else:
                    if sim < min:
                        min = sim
                
                if min == 1: break
            if min == None:
                unvisited[pos] = True
                return -1
            else:
                return min + 1
            
def solve(t):
    input()
    N, K = map(int, input().strip().split())
    R = list(map(int, input().strip().split()))
    global unvisited, tentativi
    unvisited = [True]*N
    tentativi = [None]*N

    lvl = 0
    risposta = simulate(0, K, N, R, lvl)

    print(f"Case #{t}: {risposta}")


T = int(input().strip())

for t in range(1, T + 1):
    solve(t)

sys.stdout.close()

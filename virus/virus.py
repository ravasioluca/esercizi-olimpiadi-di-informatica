T = int(input())

def search(files, M):
    mem = [] # (char, occ)

    sequences = set()

    for i in range(M, len(files[0])+1):
        sequences.update({files[0][i-M:i]})
    
    #print(sequences)

    for f in files[1:]:
        for s in sequences.copy():
            if not s in f:
                sequences.remove(s)
            if len(sequences) == 1:
                break
    
    for f in files:
        yield f.find(*sequences)
    
for i in range(T):
    input()
    Ln = list(map(int, input().split()))
    M = int(input())

    files = []
    for j in Ln:
        files.append(input())
    
    print(f"Case #{i+1}:", *search(files, M))
    


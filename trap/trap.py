N, L = map(int, input().split(" "))

song = input().strip().split(" ")[1:]
values = [0,]*len(song)

for i in range(N-1):
    other = set(input().split(" ")[1:])

    for w in range(len(song)):
        if song[w] in other:
            values[w] += 1

print(*values)

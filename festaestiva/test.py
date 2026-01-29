import random

def foo():
    f = open("input.txt", "w");
    N = random.randint(1, 1000000000)
    X = random.randint(0, 1000000000)
    Y = random.randint(X, 1000000000)

    s = f"{N} {X} {Y}\n"

    for i in range(N):
        a = random.randint(0, 1000000000)
        b = random.randint(a, 1000000000)
        s += f"{a} {b}\n"

    f.write(s)
    f.close()

import subprocess
while True:
    foo()
    subprocess.run("./a.out",  stdin=open("input.txt", "r"), check=True)

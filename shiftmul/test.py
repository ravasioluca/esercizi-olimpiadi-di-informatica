import random
import sys
import subprocess
import os

def test():
    os.system("rm input.txt")
    input = open("input.txt", "w")
    N = random.randint(1, 1000000)
    K = random.randint(1, 1000000000)
    D = random.randint(1, N);
    s = f"{N} {K} {D}\n"

    for i in range(N):
        s += f"{random.randint(1, 1000000000)} "
    s += "\n"

    input.write(s)
    input.close()

    # input = open("input.txt", "r")
    # output = open("outputfast.txt", "w")

    print("FAST")
    # result = subprocess.run("./fast", stdin=input, stdout=output, stderr=sys.stdout, check=True)
    # if(result.returncode != 0): raise Exception
    # if(result.stderr): raise Exception
    os.system("./fast < input.txt > outputfast.txt")
    # input.close();
    # output.close();
    # print("SLOW")
    # os.system("./slow < input.txt > outputslow.txt")

    test()



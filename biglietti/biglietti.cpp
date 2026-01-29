#include <stdio.h>
#include <assert.h>
#include<bits/stdc++.h>

using namespace std;
int compra(int N, int M, int A, int B) {
    return min({(N/M + min(1, N%M))*B, N/M*B + N%M*A, N*A});
}

int main() {
    FILE *fr, *fw;
    int N, M, A, B;

    fr = fopen("input.txt", "r");
    fw = fopen("output.txt", "w");

    assert(4 == fscanf(fr, "%d%d%d%d", &N, &M, &A, &B));

    fprintf(fw, "%d\n", compra(N, M, A, B));

    fclose(fr);
    fclose(fw);
    return 0;
}

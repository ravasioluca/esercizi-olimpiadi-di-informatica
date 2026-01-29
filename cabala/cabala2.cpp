#include <bits/stdc++.h>
#define nums {3, 6, 9}
#define ll long long

ll max_mod;

void rec(ll mod, int digit, int lenght, short last, int M){
  if(mod > max_mod) max_mod = mod;

  digit++;
  if(digit < lenght){
    for(int n: nums){
      if(n != last){
        rec((mod + (ll)(pow(10, digit)+0.1)*n)%M, digit, lenght, n, M);
      }
    }
  }
}


long long occulta(int N, int M) {
  max_mod = 0;
  rec(0, -1, N, 0, M);

  return max_mod;
}


int main() {
  FILE *fr, *fw;
  int T, N, M, i;

  fr = fopen("input.txt", "r");
  fw = fopen("output.txt", "w");
  assert(1 == fscanf(fr, "%d", &T));
  for (i=0; i<T; i++) {
    assert(2 == fscanf(fr, "%d %d", &N, &M));
    fprintf(fw, "%lld ", occulta(N, M));
  }

  fprintf(fw, "\n");
  fclose(fr);
  fclose(fw);
  return 0;
}

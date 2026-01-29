#include <bits/stdc++.h>
using namespace std;

const int oo = numeric_limits<int>::max();

int P[5000];
int N, K, i;

int mangia() {
  int acc, nacc;
  int CA[2][K+1];
  fill_n(CA[N%2], K+1, oo);

  for(int i=(N-1); i>=0; i--){
    for(int k=0; k<=K; k++){
      if(k-P[i] <= 0){
        acc = P[i]-k;
      }else{
        acc = CA[(i+1)% 2][k-P[i]];
      }
      nacc = CA[(i+1)% 2][k];
      CA[i%2][k] = min(acc, nacc);
    }

  }
  return CA[0][K];
}

int main() {
  freopen("input.txt", "r", stdin);
  freopen("output.txt", "w", stdout);

  cin >> N >> K;
  for(i=0; i<N; i++)
    cin >> P[i];

  cout << K + mangia() << endl;
  return 0;
}

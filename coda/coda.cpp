#include <bits/stdc++.h>
using namespace std;

vector<int> cucina(int N, int K, int X, vector<int> H) {
  vector<int> Q(X);
  for(int i: H) if(i < X) Q[i]++;

  vector<int> S(X);

  S[X-1] = Q[X-1] > 0;
  int fillable = Q[X-1] == 0;

  for(int i = X-2; i>=0; i--){
    S[i] = S[i+1];
    Q[i] = min(K, Q[i]);
    if(Q[i] > 0){
      S[i]++;
      S[i] += min(Q[i]-1, fillable);
      fillable -= min(Q[i]-1, fillable);
      fillable = min(max(K-Q[i], 0), fillable);
    }else{
      fillable++;
    }
  }

  return S;
  
}

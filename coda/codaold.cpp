#include <bits/stdc++.h>
#define d(x) cerr << __LINE__ << ": " << #x << " = " << x << endl
using namespace std;
#define llu long long unsigned
#define ll long long

vector<int> cucina(int N, int K, int X, vector<int> H) {
  vector<int> C(X);
  int last = H[0];
  bool changed = false;

  for(auto i: H){
    if(i > X) continue;
    else{
      C[i] += 1;
      if(i != last) changed = true;
      last = i;
    }
  }

  vector<int> result(X);
  vector<int> coda(X);
  ll i = X-1;

  if(not changed){
    for(int n=last; n<X; n++){
      result[n] = max(N - (n-last) - min(N-X, 0), 0);
    }

    return result;
  }

  coda[i] = min(K, C[i]) > 0;
  result[i] = coda[i];
  
  vector<unsigned> avabile;
  llu bottleneck = X;

  if((coda[i]) == 0) avabile.push_back(i);

  for(i=X-2;i>=0; i--){
    result[i] = result[i+1];
    llu j = 0;
    avabile.push_back(i);
    for(llu guys=C[i]; (guys > 0) and (not avabile.empty()) and j<X; guys--){ 
      llu back = avabile.back();
      if(bottleneck < back){
        break;
      }
      if(K<N){
        for(j=i; j<=back; j++){
          if(coda[j] == (K-1)){
            if(j < bottleneck){
              bottleneck = j;
            } 
          }
        }
        for_each(coda.begin()+i, coda.begin()+back+1, [](int &n){ n++;});
      }
      result[i]++;
      avabile.pop_back();
    }
  }
  return result;
}

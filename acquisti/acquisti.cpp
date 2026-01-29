#include <bits/stdc++.h>
#define ll long long
using namespace std;

vector<ll> calcola(int T, int M, vector<ll> S, const vector<ll> P) {
  vector<ll> R(M);
  vector<pair<ll, ll>> V(M);

  for(int i=0; i<M; i++){
    V[i] = {P[i], i};
  }
  sort(V.begin(), V.end());

  ll result = 0;
  ll spazio = 0;
  ll oldspace = 0;
  ll tot, usable;
  pair<ll, ll> curr;
  int j = 0;

  for (int i = 0; i < M; i++) {
    curr = V[i];
    spazio += curr.first - oldspace;

    for(; j < T; j++) {
      tot = j*S[j];
      if(tot <= spazio){
        spazio -= tot; result += S[j]; S[j] = 0;
      }else if(j <= spazio){
        usable = spazio/j;
        spazio -= usable*j;
        result += usable;
        S[j] -= usable;
      }
      if(j > spazio) break;

    }

    R[curr.second] = result;
    oldspace = curr.first;
  }

  return R;
}

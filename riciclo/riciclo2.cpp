#include<vector>
#pragma GCC optimize("O3")

#define ll long long
using namespace std;

long long riciclo(int N, int M, vector<int> T, vector<int> P) {
  // Backup di P
  vector<int> cP(P);

  // Calcola la quantità di peso massima che possono portare i camion
  ll max_w = 0;

  for(auto const t: T){
    ll i=0;
    while(t > 1<<i) i++;

    ll debt = 0;

    while(i >= 0){
      if((t&(1<<i)) >> i) debt ++;

      if(i < M and P[i] > 0){
        ll taken = min((ll)P[i], debt);
        debt -= taken; P[i] -= taken;
        max_w += taken * (1 << i);
      }
      i--; debt *= 2;
    }
  }

  P = cP;

  ll i=0;
  ll max_p = 0;
  for(ll p: P){
    ll remove = min(max_w / (1<<i), p);
    max_w -= remove*(1<<i); p-= remove; max_p += remove;

    if(max_w < (1<<i)){
      return max_p;
    }
    i++;
  }
  return max_p;
}

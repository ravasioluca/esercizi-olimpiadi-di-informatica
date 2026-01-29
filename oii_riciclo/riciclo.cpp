#include <bits/stdc++.h>
#define llu long long unsigned
using namespace std;

long long riciclo(int N, int M, vector<int> T, vector<int> P) {
  vector<int> cP(P);
  llu max_w = 0;
  sort(T.begin(), T.end());

  for(auto const t: T){
    int i=0;
    while(t > 1<<i) i++;

    int debt = 0;

    while(i >= 0){
      bool has_digit = (t&(1<<i)) != 0;
      if(has_digit) debt ++;

      if(i < M and P[i] > 0){
        int taken = min(P[i], debt);
        debt -= taken; P[i] -= taken;
        max_w += taken * (1 << i);
      }
      i--; debt *= 2;
    }
  }
  P = cP;

  int i=0;
  auto t = T.begin();
  int max_p = 0;
  for(int p: P){
  start:
    int taken = min(p, (int)(min((llu)*t, max_w)/(1<<i)));
    max_w -= taken * (1<<i);
    *t -= taken * (1<<i);
    p -= taken;
    max_p += taken;

    if(*t < max_w){
      t++;
      if(t == T.end()) return max_p;
      goto start;
    }
    if(max_w < (1<<i)) return max_p;
    
    i++;
  }
  return max_p;
}

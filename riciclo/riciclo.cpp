#include<vector>
#pragma GCC optimize("O3")
using namespace std;

#define f first
#define s second
#define pb push_back
#define rb pop_back

typedef long long ll;


#define deb(x) cerr << __LINE__ << ": " << #x << " = " << (x) << endl

ll cache1, cache2;

long long riciclo(int N, int M, vector<int> T, vector<int> P){
  ll value = 0;

  vector<int> Pu(M);

  for(ll C: T){
    ll mask = 1 << (M-1);
    ll avabile = 0;
    for(int pt=M-1; pt>=0; pt--){
      if(P[pt] != 0){
        avabile += (C & mask)>>pt;

        if(avabile > P[pt]){
          avabile -= P[pt];
          value += P[pt]<<pt;
        }else{
          value += avabile<<pt;
          avabile = 0;
        }
      }
      avabile <<= 1;
      mask >>= 1;
    }
  }

  ll counter = 0;

  for(int pt=0; pt<M; pt++){
    while((value - (1 << pt)) >= 0 && P[pt] > 0){
      value -= 1 << pt;
      P[pt]--; counter++;
    }
  }
  return counter;
}

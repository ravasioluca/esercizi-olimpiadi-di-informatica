#include <bits/stdc++.h>
#define MS 2000

using namespace std;

int pulisci(int N, int M, vector<string> S) {
  vector<bitset<MS>> R(N);

  int i = 0;
  for(auto s: S){
    R[i] = bitset<MS>(s); i++;
  }

  bitset<MS> vertical;
  vertical.set(); vertical >>= (MS - N);

  bitset<MS> orizontal;
  orizontal.set(); orizontal >>= (MS - M);

  bitset<MS> band;
  bitset<MS> bor;

  int removed = 0;
  const int col = M;
  const int wid = N;
  bool changed = true;
  bool parsed;

  while(changed){
    changed = false;
    parsed = false;

    band.set();
    bor.reset();

    for(int i=0; i<R.size(); i++){
      auto line = R[i] & orizontal;

      if((line.none() or line == orizontal) and vertical[i]){
        vertical[i] = 0;
        removed += M; N--;
        changed = true;
      }


      if(vertical[i]){
        band &= line;
        bor |= line;
        parsed = true;
      }
    }

    if(!parsed) continue;

    bor.flip();


    for(int i=0; i<col; i++){
      if((band[i] or bor[i]) and orizontal[i]){
        orizontal[i] = 0;
        removed += N; M--;
        changed = true;
      }
    }
  }

  assert(col*wid - removed >= 0);
  return col*wid - removed;

}

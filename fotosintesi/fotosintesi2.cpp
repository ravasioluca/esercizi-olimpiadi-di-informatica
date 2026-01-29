#include <bits/stdc++.h>

static long long unsigned int M = 269896341537443LLU;
#define hash (A*2LL+B*3LL+C*5LL)%M

using namespace std;

int fotosintesi (int N, std::string S) {
  for(auto &s: S) s -= 'A';
  unordered_map<long long unsigned, int> DICT;
  DICT.reserve(N);
  DICT[0] = -1;
  long long A, B, C; A = 0; B = 0; C = 0;

  int size = 0;

  for(int i=0; i<N; i++){
    A--; B--; C--;
    if(S[i] == 0) A+=3;
    if(S[i] == 1) B+=3;
    if(S[i] == 2) C+=3;

    if(DICT.count(hash)){
      size = max(size, i - DICT[hash]);
    }else{
      DICT.emplace(hash, i);
    }

  }

  return size;
}

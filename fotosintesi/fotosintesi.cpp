#include <bits/stdc++.h>

using namespace std;

int fotosintesi (int N, std::string S) {
  for(auto &s: S) s -= 'A';

  vector<vector<int>> prefix_sum(3, vector<int>(N+1));

  prefix_sum[0][0] = 0;
  prefix_sum[1][0] = 0;
  prefix_sum[2][0] = 0;


  for(int i=0; i<N; i++){
    prefix_sum[0][i+1] = prefix_sum[0][i];
    prefix_sum[1][i+1] = prefix_sum[1][i];
    prefix_sum[2][i+1] = prefix_sum[2][i];

    prefix_sum[S[i]][i+1] += 3;
    prefix_sum[0][i+1] -= 1;
    prefix_sum[1][i+1] -= 1;
    prefix_sum[2][i+1] -= 1;
  }

  for(int i=0; i<N+1; i++){
    cerr << "(" << prefix_sum[0][i] << ", " << prefix_sum[1][i] << ", " << prefix_sum[2][i] << ")" << endl;
  }

  int base = 3;
  while(base < S.length()) base *= 3;

  int size = 0;
  for(int curr=base; curr > 1; curr /= 3){
    for(int _ = 0; _<2; _++){
      size += curr;
      bool flag = false;
      if(size > N){
        size -= curr;
        break;
      }
      for(int i=0; i<N+1-size; i++){
        // cerr << ((prefix_sum[0][i+size] - prefix_sum[0][i] == 0) && (prefix_sum[1][i+size] - prefix_sum[1][i] == 0) && (prefix_sum[2][i+size] - prefix_sum[2][i] == 0)) << endl;
        if((prefix_sum[0][i+size] - prefix_sum[0][i] == 0) &&
           (prefix_sum[1][i+size] - prefix_sum[1][i] == 0) &&
           (prefix_sum[2][i+size] - prefix_sum[2][i] == 0)){
          flag = true;
          cerr << "HELLOE" << endl;
          break;
        }

      }

      if(flag == false){
        size -= curr;
        break;
      }
    }

  }


  return size;
}

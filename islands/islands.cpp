#include <bits/stdc++.h>
using namespace std;
#define f first
#define s second

int expand(vector<vector<int>> & M, int i, int j, int R, int C){
  queue<pair<int, int>> que;
  que.push({i, j});

  int result = 1;
  pair<int, int> current;
  while(not que.empty()){
    current = que.front();
    que.pop();

    if((current.f == 0) or (current.f == (R-1)) or (current.s == 0) or (current.s == (C-1))){
      result = 0;
      continue;
    }

    for(auto si: {-1, 1}){
      if(M[current.f+si][current.s] == 1){
        M[current.f+si][current.s] = 0;
        que.push({current.f+si, current.s});
     }
    }

    for(auto sj: {-1, 1}){
     if(M[current.f][current.s+sj] == 1){
      M[current.f][current.s+sj] = 0;
      que.push({current.f, current.s+sj});
     }
   }
  }

  return result;
}

int main() {
//  freopen("input.txt", "r", stdin);
//  freopen("output.txt", "w", stdout);
  int R, C;
  cin >> R >> C;

  vector<vector<int>> M(R, vector<int>(C));

  for(int i=0; i<R; i++)
    for (int j=0; j<C; j++)
      cin >> M[i][j];

  int res = 0;
  for(int i=1; i<(R-1); i++){
    for (int j=1; j<(C-1); j++){
      if(M[i][j] == 1){
        res += expand(M, i, j, R, C);
      }
    }
  }

  cout << res << endl; // print the result
  return 0;
}

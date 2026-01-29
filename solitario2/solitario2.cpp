#include <bits/stdc++.h>
using namespace std;

int N, M, mx;

bool can_add(const vector<vector<bool>> &G, pair<int, int> p){
  for(int r: {-1, 0, 1}){
    for(int c: {-1, 0, 1}){
      if((r == 0) and (c == 0)) continue;
      if(p.first + 2*r >= N or p.second + 2*c >= M) continue;
      if(p.first + 2*r < 0 or p.second + 2*c < 0) continue;

      // d(p.first + 2*r); d(p.second + 2*c);
      if(G[p.first + r][p.second + c] and G[p.first + 2*r][p.second + 2*c])
        return false;
    }
  }

  for(int r: {0, 1}){
    for(int c: {-1, 0, 1}){
      if((r == 0) and (c == 0)) continue;
      if(p.first + r >= N or p.second + c >= M) continue;
      if(p.first + r < 0 or p.second + c < 0) continue;
      
      if(p.first - r >= N or p.second - c >= M) continue;
      if(p.first - r < 0 or p.second - c < 0) continue;

      if(G[p.first + r][p.second + c] and G[p.first - r][p.second - c])
        return false;

    }
  }

  return true;
}

void rec(vector<vector<bool>> &G, int changed=0, int index=0){
  int rimanenti = N*M - index + 1;

  for(int i=index/M; i<N; i++){
    for(int j=index%M; j<M; j++){
      index = 0;
      if(changed + (2*rimanenti/3 + (2*rimanenti %3 != 0)) <= mx) return;
      if(G[i][j]) continue;

      if(can_add(G, {i, j})){
        G[i][j] = true;
        rec(G, changed+1, i*M+j+1);
        G[i][j] = false;
      }
      rimanenti--;
    }
  }
  
  if(changed > mx){
    mx = changed;
  }
}

int gioca(int N, int M, vector<vector<bool>> G)
{
  mx = 0;
  rec(G);
  return mx;
}


int main()
{
  cin >> N >> M;

  bool val;
  vector<vector<bool>> G(N, vector<bool>(M));
  for(int i=0; i<N; i++){
    for(int j=0; j<M; j++){
      cin >> val; G[i][j] = val;
    }
  }

  cout << gioca(N, M, G) << endl;
}

#include<bits/stdc++.h>
#pragma GCC optimize("Ofast")
using namespace std;

#define f first
#define s second
#define pb push_back
#define rb pop_back

typedef long long ll;
typedef long long unsigned llu;
typedef ll num;

const num oo = numeric_limits<num>::max();
typedef pair<int, int> ii;
typedef vector<num> vi;
typedef vector<vi> mi;

#define deb(x) cerr << __LINE__ << ": " << #x << " = " << (x) << endl

using namespace std;

int pianifica(int N, int L, vector<vector<int>> F) {
  vector<vector<pair<int, int>>> AL(N);
  for(int i=0; i<N; i++){
    AL[i].reserve(16);
  }
  for(int i=0; i<L; i++){
    for(int j=0; j<F[i].size(); j++){
      AL[F[i][j]].emplace_back(i, j);
    }
  }

  queue<int> Q;
  int visit[100000] = {0};
  vector<size_t> used(L, numeric_limits<size_t>::max());
  Q.push(0);

  int curr;
  int time = 0;

  while(!Q.empty()){
    int S = Q.size();
    for(int i=0; i<S; i++){
      curr = Q.front();
      Q.pop();

      if(visit[curr] == true) continue;
      else visit[curr] = true;

      for(auto l: AL[curr]){
        size_t too = min(F[l.f].size(), used[l.f]);
        if(used[l.f] < l.s) continue;
        else used[l.f] = l.s;

        for(int j=l.s+1; j<too; j++){
          if(!visit[F[l.f][j]]) Q.push(F[l.f][j]);
          if(F[l.f][j] == N-1) return time;
        }
      }
    }
    time++;
  }



  return -1;

}

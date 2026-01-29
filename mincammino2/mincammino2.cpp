#include <bits/stdc++.h>
using namespace std;

#define f first
#define s second
#define pb push_back
#define rb pop_back

typedef long long ll;
typedef long long unsigned llu;
typedef ll num;

const num oo = numeric_limits<num>::max();
typedef pair<num, num> ii;
typedef vector<num> vi;
typedef vector<vi> mi;

#define deb(x) cerr << __LINE__ << ": " << #x << " = " << (x) << endl



void mincammino(int N, int M, vector<int> X, vector<int> Y, vector<int> P, vector<long long>& D) {
  fill(D.begin(), D.end(), -1);
  D[0] = 0;

  vector<bool> visited(N, false);

  vector<vector<ii>> G(N, vector<ii>());

  for(int i=0; i<M; i++){
    G[X[i]].emplace_back(P[i], Y[i]);
  }

  priority_queue<ii, vector<ii>, greater<ii>> PQ;

  PQ.push({0, 0});

  ii curr;

  while(!PQ.empty()){
    curr = PQ.top();
    PQ.pop();

    if(!visited[curr.s]) visited[curr.s] = true;
    else continue;

    for(ii arch: G[curr.s]){
      if(D[arch.s] == -1 or D[arch.s] > arch.f+curr.f){
        PQ.push({curr.f + arch.f, arch.s});
        D[arch.s] = curr.f + arch.f;
      }
    }
  }
}

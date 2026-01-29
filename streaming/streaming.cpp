#include<bits/stdc++.h>
using namespace std;

#define f first
#define s second

#define ll long long
#define llu long long unsigned
#define oo INT_MAX;

#define pb push_back
#define rb pop_back

#define d(x) cerr << __LINE__ << ": " << #x << " = " << x << endl

typedef pair<int,int> ii;
typedef vector<int> vi;
typedef vector<vi> mi;

long long bfs(int N, long long K, vector<int> P, vector<int> F) {
  ll M = 0;
  priority_queue<ii> PQ;
  for(int i=0; i<N; i++){
    PQ.push({P[i], F[i]});
  }

  ll last = PQ.top().f;
  ii curr;
  ll G=0;
  vector<int> V;
  while(! PQ.empty()){
    G=0;
    curr = PQ.top(); PQ.pop();
    for(int &e: V){
      e-=last-curr.f;
      if(e > 0) G += e;
    }
    V.push_back(curr.f - curr.s);
    G += max(curr.f - curr.s, 0);
    M = max(M, G);
    last = curr.f;
  }

	return M;
}

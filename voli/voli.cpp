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

typedef pair<ll,ll> ii;
typedef vector<ll> vi;
typedef vector<vi> mi;

struct fly{
  ll cost, whr, com;

  bool operator>(fly other) const{
    return cost > other.cost;
  }

};

long long plan(int N, int M, int K, vector<int> A, vector<int> B, vector<int> L, vector<int> C, vector<int> T) {
  vector<vector<fly>> AL(N);
  fly curr; ll price;
  for(int i=0; i<M; i++){
    AL[A[i]].push_back({L[i], B[i], C[i]});
    AL[B[i]].push_back({L[i], A[i], C[i]});
  }

  for(int i=0; i<N; i++){
    for(int c=0; c<K; c++){
      queue<ii> Q; Q.push({0, i});
      unordered_map<int, int> mem;
      while(!Q.empty()){
        ii node = Q.front(); Q.pop();
        if(i != node.s) AL[i].push_back({node.f, node.s, c});
        for(fly to: AL[node.s]){
          if(c == to.com and (mem.find(to.whr) != mem.end() and (node.f + to.cost) < mem[to.whr])){
            Q.push({node.f + to.cost, to.whr});
            mem[to.whr] = node.f + to.cost;
          }
        }
      }
    }
  }

  priority_queue<fly, vector<fly>, greater<fly>> PQ;
  PQ.push({0, 0, -1});

  vector<ll> V(N, numeric_limits<ll>::max());
  V[0] = 0;

  while(true){
    curr = PQ.top(); PQ.pop();
    cerr << curr.whr << " " << curr.cost << " " << curr.com << endl;
    if(curr.whr == (N-1)) return curr.cost;
    if(curr.cost > V[curr.whr]) continue;
    
    for(fly F: AL[curr.whr]){
      if(F.com == curr.com) continue;
      price = curr.cost + F.cost + T[F.com];
      if(price > V[F.whr]) continue;
      if(curr.com == -1 or V[F.whr] == 0) PQ.push({price, F.whr, F.com});
    }
  }
}



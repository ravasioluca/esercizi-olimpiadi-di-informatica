#include<bits/stdc++.h>
using namespace std;

#define f first
#define s second

#define ll long long
#define llu long long unsigned
const ll oo = numeric_limits<ll>::max();

#define pb push_back
#define rb pop_back

#define d(x) cerr << __LINE__ << ": " << #x << " = " << x << endl

typedef pair<ll,int> ii;
typedef vector<ll> vi;
typedef vector<vi> mi;

ll smaltisci(int N, int M, vector<int> A, vector<vector<int>> B) {
  vector<vector<int>> AL(N+1);
  for(int p=0; p<M; p++){
    if(B[p].empty()) B[p] = {N};
    for(int t: B[p]) AL[t].emplace_back(p);
  }

  priority_queue<ii, vector<ii>, greater<ii>> frontiera = {};
  for(int p: AL[N]) if(B[p].size()==1) frontiera.emplace(1, p);

  vi cost(N+1, oo); cost[N] = 0;

  ii curr;
  while(cost[0] == oo){
    curr=frontiera.top(); 
    frontiera.pop();
    if(curr.f < cost[A[curr.s]]) cost[A[curr.s]] = curr.f;
    else continue;

    for(int p: AL[A[curr.s]]){
      if(cost[A[p]] != oo) continue;

      ll val = 1;
      for(ll t: B[p]) if(cost[t] == oo or t == 0){
        val = 0; 
        break;
      }else val += cost[t];

      if(val) frontiera.emplace(val, p);
    }
  }

  return cost[0];
}

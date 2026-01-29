#include<vector>
#include<algorithm>
#include<limits>
#include<climits>
#include<queue>
#include<array>
#include<iostream>
#pragma GCC optimize("O3")
using namespace std;

#define f first
#define s second
#define pb push_back
#define rb pop_back

typedef long long ll;
typedef long long unsigned llu;
typedef ll num;

const num oo = numeric_limits<num>::max();
typedef pair<ll, ll> ii;
typedef vector<num> vi;
typedef vector<vi> mi;

#define deb(x) cerr << __LINE__ << ": " << #x << " = " << (x) << endl

static array<vector<ii>, 100000> AL;
array<ll, 100000> distanza_bar;
array<ll, 100000> distanza_entrata;
array<ll, 100000> distanza_uscita;
array<ll, 100000> shock_values;
array<ii, 100000> nodes;
array<ii, 100000> shock_points;

vector<long long> shorten(int N, int M, int Q, vector<long long> K, vector<int> A, vector<int> B, vector<int> C) {
  vi ans(Q, oo);
  distanza_bar.fill(oo);
  distanza_entrata.fill(oo);
  distanza_uscita.fill(oo);

  for(ll i=0; i<M; i++){
    AL[A[i]].emplace_back(B[i], C[i]);
    AL[B[i]].emplace_back(A[i], C[i]);
  }
  
  priority_queue<ii, vector<ii>, greater<ii>> PQ;
  PQ.emplace(0, 1);
  
  ll count = 0;
  while(count < N){
    ii curr = PQ.top(); PQ.pop();
    if(curr.f < distanza_bar[curr.s]){
      distanza_bar[curr.s] = curr.f; count++;
      for(ii edge: AL[curr.s]){
        if(curr.f+edge.s < distanza_bar[edge.f]){
          PQ.emplace(curr.f+edge.s, edge.f);
          distanza_bar[edge.f] = curr.f+edge.s+1;
        }
      }
    }
  }
  
  PQ = priority_queue<ii, vector<ii>, greater<ii>>();
  PQ.emplace(0, 0);
  
  count = 0;
  while(count < N){
    ii curr = PQ.top(); PQ.pop();
    if(curr.f < distanza_entrata[curr.s]){
      distanza_entrata[curr.s] = curr.f; count++;
      for(ii edge: AL[curr.s]){
        if(curr.f+edge.s < distanza_entrata[edge.f]){
          PQ.emplace(curr.f+edge.s, edge.f);
          distanza_entrata[edge.f] = curr.f+edge.s+1;
        }
      }
    }
  }
  
  PQ = priority_queue<ii, vector<ii>, greater<ii>>();
  PQ.emplace(0, 2);
  
  count = 0;
  while(count < N){
    ii curr = PQ.top(); PQ.pop();
    if(curr.f < distanza_uscita[curr.s]){
      distanza_uscita[curr.s] = curr.f; count++;
      for(ii edge: AL[curr.s]){
        if(curr.f+edge.s < distanza_uscita[edge.f]){
          PQ.emplace(curr.f+edge.s, edge.f);
          distanza_uscita[edge.f] = curr.f+edge.s+1;
        }
      }
    }
  }

  for(int i=0; i<N; i++){
    nodes[i].f = distanza_entrata[i] + distanza_bar[i]*2 + distanza_uscita[i];
    nodes[i].s = distanza_bar[i];
  }

  sort(nodes.begin(), nodes.begin()+N);
  
  int S = 1;
  ii last = nodes[0];
  for(int i=1; i<N; i++){
    if(nodes[i].s - last.s >= nodes[i].f - last.f && nodes[i] != last){
      if(last.f == nodes[i].f){
        last.s = nodes[i].s;
        continue;
      }
      shock_points[S-1] = last;
      last = nodes[i];
      S++;
    }
  }
  shock_points[S-1] = last;

  shock_values[0] = 0;
  for(int i=1; i<S; i++){
    shock_values[i] = shock_points[i].f - shock_points[i-1].f + shock_points[i-1].s;
  }

  for(int query = 0; query < Q; query++){
    ll idx = 1;
    while (idx < S) idx <<= 1;
    idx >>= 1;
    ll pos = 0;
    for (; idx > 0; idx >>= 1) {
      if (pos + idx < S && shock_values[pos + idx] <= K[query]) {
        pos += idx;
      }
    }

    // compute dummy distance using shock_points[pos]
    ll f = shock_points[pos].first;
    ll s = shock_points[pos].second;
    ll reduction = 2 * min(K[query], s) + max(0LL, K[query] - s);
    ll dummy = max(f - reduction, 0LL);
    ans[query] = dummy;
  }
  return ans;
}


#include<bits/stdc++.h>
#include <numeric>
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


long long costruisci(int N, int M, vector<long long>& H, vector<int>& A, vector<int>& B, vector<int>& C) {
  vector<vector<ii>> MEM(N);
  for(int i=0; i<M; i++){
    MEM[A[i]].emplace_back(B[i], C[i]);
  }

  priority_queue<ii, vector<ii>, greater<ii>> PQ;

  for(int i=0; i<N; i++){
    PQ.emplace(H[i], i);
  }

  vector<bool> visited(N, false);

  int V = 0;

  ii curr;
  while(!PQ.empty() and V < N){
    curr = PQ.top(); PQ.pop();

    if(visited[curr.s]) continue;
    else{
      visited[curr.s] = true;
      V++;
    }

    for(ii limit: MEM[curr.s]){
      if(limit.s + curr.f < H[limit.f]){
        H[limit.f] = limit.s + curr.f;
        PQ.emplace(H[limit.f], limit.f);
      }
    }
  }

  return accumulate(H.begin(), H.end(), 0ll);
}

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

struct FT{
  vi V;
  int size;
  int M = 1;
  FT(int size): size(size){
    V = vi (size);
    while(M <= size) M <<= 1;
    M >>= 1;
  }

  void set(int i){ add(i, 1); }

  void unset(int i){ add(i, -1); }

  void add(int i, int x){
    if(i >= size) return;
    V[i] += x;
    add(i | (i+1), x);
  }

  int prfx(int i){
    if(i < 0) return 0;
    return V[i] + prfx((i & (i+1)) -1);
  } 

  int find(int i){
    int p = 0;
    int bit = M;

    while(bit > 0){
      p += bit;
      if(i < prfx(p)) p -= bit;
      bit >>= 1;
    }

    return p + 1;
  }
};

mi AL;
vector<ii> compressed;

int DFS(bool max_min, int node, int parent, FT &ft, vi const &ND, vi const &C){
  ft.set(ND[node]);
  int val;
  if(AL[node].size() == 1){
    val = ft.find(C[node]);
  }else{
    if(max_min == 0) val = 0;
    else val = oo;

    for(int near: AL[node]){
      if(near == parent) continue;

      int choice = DFS(!max_min, near, node, ft, ND, C);

      if(max_min == 0){
        val = max(choice, val);
      }else{
        val = min(choice, val);
      }
    }
  }

  ft.unset(ND[node]);
  return val;
}

int visita(int N, vector<int> &A, vector<int> &B, vector<int> const &D, vector<int> &C){
  for(int i=0; i<N; i++) compressed.emplace_back(D[i], i);

  sort(compressed.begin(), compressed.end());

  vi ND(N);
  for(int i=0; i<N; i++) ND[compressed[i].s] = i+1;

  FT ft(N+1);
  AL = mi(N);
  for(int i=0; i<(N-1); i++){
    AL[A[i]].pb(B[i]);
    AL[B[i]].pb(A[i]);
  }

  return compressed[DFS(0, 0, -1, ft, ND, C)-1].f;
}


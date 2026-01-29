#include<bits/stdc++.h>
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

struct fire{
  int dist_1;
  int dist_2;

  unsigned short parent;
  unsigned short id;
  unsigned short size;

  fire(ii POS, int N, short unsigned ID){
    dist_1 = min(POS.f, N-1-POS.s); dist_2 = min(N-1-POS.f, POS.s);
    parent = ID; id = ID; size = 1;
  }

  void reset(ii POS, int N){
    dist_1 = min(POS.f, N-1-POS.s); dist_2 = min(N-1-POS.f, POS.s);
    parent = id; size = 1;
  }

  fire(){};
};

vector<fire> INFERNO;


fire get_repr(fire F){
  fire X = F;
  while(X.parent  != X.id){
    X = INFERNO[X.parent];
  }
  while(F.parent  != F.id){
    INFERNO[F.id].parent = X.id;
    F = INFERNO[F.parent];
  }
  return X;
}

void join(fire a, fire b){
  a = get_repr(a);
  b = get_repr(b);

  if(a.id == b.id) return;

  if(a.size < b.size) swap(a, b);

  b.parent = a.id;
  a.dist_1 = min(a.dist_1, b.dist_1);
  a.dist_2 = min(a.dist_2, b.dist_2);
  a.size += b.size;

  INFERNO[a.id] = a;
  INFERNO[b.id] = b;
}

int alzati(int N, int M, int X[], int Y[]) {
  INFERNO.clear();
  INFERNO.resize(M);

  for(int i=0; i<M; i++){
    INFERNO[i] = fire({X[i], Y[i]}, N, i);
  }

  vector<pair<pair<int, bool>, pair<short, short>>> events;
  int dist;

  int block_size = 1 + M/5;

  vector<pair<pair<int, bool>, pair<short, short>>> cache;
  for(int i=0; i<M; i++){
    events.push_back({{INFERNO[i].dist_1, 0}, {i, -1}});
    events.push_back({{INFERNO[i].dist_2, 0}, {-1, i}});

    for(int j=i+1; j<M; j++){
      if(X[INFERNO[i].id] == X[INFERNO[j].id] or Y[INFERNO[i].id] == Y[INFERNO[j].id]){
        dist = (abs(X[INFERNO[i].id] - X[INFERNO[j].id]) + abs(Y[INFERNO[i].id] - Y[INFERNO[j].id]))/2;
      }else{
        dist = (abs(X[INFERNO[i].id] - X[INFERNO[j].id]) + abs(Y[INFERNO[i].id] - Y[INFERNO[j].id]) - 1)/2;
      }
      cache.push_back({{dist, 1}, {i, j}});
    }

    if(i % block_size == 0 or i == M-1){
      sort(cache.begin(), cache.end());
      for(auto e: cache){
        if(get_repr(INFERNO[e.s.f]).id != get_repr(INFERNO[e.s.s]).id){
          events.push_back(e);
          join(INFERNO[e.s.f], INFERNO[e.s.s]);
        }
      }

      for(int i=0; i<M; i++){
        INFERNO[i].reset({X[i], Y[i]}, N);
      }
      cache.clear();

    }

  }

  sort(events.begin(), events.end());

  fire repr;

  for(auto e: events){
    if(e.f.s == 0){
      repr = get_repr(INFERNO[max(e.s.f, e.s.s)]);
      if(repr.dist_1 <= e.f.f and repr.dist_2 <= e.f.f) return e.f.f-1;
    }else{
      join(INFERNO[e.s.f], INFERNO[e.s.s]);
      repr = get_repr(INFERNO[e.s.f]);
      if(repr.dist_1 <= e.f.f and repr.dist_2 <= e.f.f) return e.f.f-1;
    }
  }

  assert(false);
}


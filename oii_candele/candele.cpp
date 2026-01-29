#include<bits/stdc++.h>
using namespace std;

#define f first
#define s second

#define ll long long
#define llu long long unsigned
#define oo INT_MAX;

#define pb push_back
#define rb pop_back

#define deb(x) cerr << __LINE__ << ": " << #x << " = " << x << endl

typedef pair<ll, ll> ii;
typedef vector<ll> vi;
typedef vector<vi> mi;


//IDEA: l, r
void brucia(int N, vector<int> &M, vector<int> &B, vector<long long> &T) {
  vi M_relative(N);
  vector<ii> M_sorted(N);

  for(int i=0; i<N; i++){
    M_sorted[i] = {M[i], i};
  }

  sort(M_sorted.begin(), M_sorted.end());

  for(int i=0; i<N; i++){
    M_relative[M_sorted[i].s] = i;
  }

  for(int i=0; i<N; i++){
    T[i] = -1;
  }

  T[0] = 0;

  int l = -1;
  int r = -1;
  int limit_L = -1;
  int limit_R = -1;

  priority_queue<ii> Q;
  Q.emplace(0, 0);

  vector<bool> V(N, false);


  while(!Q.empty()){
    int curr = Q.top().s;
    Q.pop();

    if(V[curr]) continue;
    else V[curr] = true;


    if(B[curr] < M[curr]){
      // Verso sinistra <--
      while(M_relative[curr] + 1 < N and M_sorted[M_relative[curr]].f == M_sorted[M_relative[curr]+1].f){
        T[M_sorted[M_relative[curr]+1].s] = T[curr];
        curr = M_sorted[M_relative[curr]+1].s;
      }

      int limit = B[curr];

      for(int i=M_relative[curr]; limit <= M_sorted[i].f and i>=0; i--){
        int id = M_sorted[i].s;
        ll elapsed = T[curr] + ((ll)M[curr] - M_sorted[i].f);

        if(T[id] == -1 or elapsed < T[id]){
          if(B[id] > M[id]) Q.emplace(elapsed, id);
          else limit = min(B[id], limit);
          T[id] = elapsed;
        }

      }

    }else{
      // Verso destra -->

      while(M_relative[curr] - 1 >= 0 and M_sorted[M_relative[curr]].f == M_sorted[M_relative[curr]-1].f){
        T[M_sorted[M_relative[curr]-1].s] = T[curr];
        curr = M_sorted[M_relative[curr]-1].s;
      }

      int limit = B[curr];

      for(int i=M_relative[curr]; M_sorted[i].f <= limit and i<N; i++){
        int id = M_sorted[i].s;
        ll elapsed = T[curr] + (M_sorted[i].f - (ll)M[curr]);

        if(T[id] == -1 or elapsed < T[id]){
          if(B[id] < M[id]) Q.emplace(elapsed, id);
          else limit = max(B[id], limit);
          T[id] = elapsed;
        }
      }


    }

  }



}



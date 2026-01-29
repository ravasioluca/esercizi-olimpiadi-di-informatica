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
typedef pair<num, num> ii;
typedef vector<num> vi;
typedef vector<vi> mi;

#define deb(x) cerr << __LINE__ << ": " << #x << " = " << (x) << endl


long long int percorri(int N, long long int L, long long int D[], long long int P[]) {
  vector<ii> D_M(N);
  vector<ll> D_m(N);
  vector<ii> DP(N);

  for(int i=0; i<N; i++){
    DP[i].f = D[i];
    DP[i].s = P[i];
  }

  sort(DP.begin(), DP.end());

  for(int i=0; i<N; i++){
    D_M[i].f = DP[i].f + DP[i].s;
    D_M[i].s = i;
  }

  for(int i=0; i<N; i++){
    D_m[i] = DP[i].f - DP[i].s;
  }
  sort(D_M.begin(), D_M.end());

  ll pos = 0;
  ll result = 0;

  for(ll M=0; M<N; M++){
    if(D_m[D_M[M].s] > pos && pos < D[M]){
      result = max(result, D_M[M].f - pos);
      pos = D_m[D_M[M].s];
    }
  }
  result = max(result, L - pos);

	return result;
}


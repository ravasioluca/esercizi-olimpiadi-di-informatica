#include<bits/stdc++.h>
using namespace std;

#define f first
#define s second
#define pb push_back
#define rb pop_back

typedef long long ll;
typedef long long unsigned llu;
typedef int num;

const num oo = numeric_limits<num>::max();
typedef pair<num, num> ii;
typedef vector<num> vi;
typedef vector<vi> mi;

#define deb(x) cerr << __LINE__ << ": " << #x << " = " << x << endl

vector<int> T;
int N, K;

int rec(int i, int m, int k){
  m = min(T[i], m);
  if(i == N-1) return m;
  if(k==1) return rec(i+1, m, k);
  return max(m + rec(i+1, oo, k-1), rec(i+1, m, k));
}

int main(){
  cin >> N >> K;
  T.resize(N);
  for(int &t: T) cin >> t;

  vector<vector<pair<int, int>>> DP(K, vector<pair<int, int>>(N));

  DP[0][N-1] = {T[N-1], 0};
  for(int i=N-2; i>=0; i--) DP[0][i] = min(DP[0][i+1], {T[i], 0});

  for(int i = 1; i<K; i++){
    DP[i][N-1] = {T[N-1], 0};

    for(int j=N-2; i>=0; i--){
      int comi = DP[i-1][j+1].f + DP[i-1][j+1].s;
      int pros = min(DP[i][j+1].f, T[j]) + DP[i][j+1].s;

      if(comi >= pros){
        DP[i][j] = {T[j], comi};
      }else{
        DP[i][j] = {min(T[j], DP[i][j+1].f), DP[i][j+1].s};
      }
    }
  }
}


#include <bits/stdc++.h>
using namespace std;

int N, B, totC;
vector<int> P, C;
vector<vector<int>> memo;

int f(int c, int n){
  if(c == 0) return 0;
  if(n == 0) return 1000000001;

  if(memo[c][n] != -1) return memo[c][n];

  if(C[n-1] <= c){
    memo[c][n] = min(
      f(c-C[n-1], n-1) + P[n-1],
      f(c, n-1)
    );
  }else{
    memo[c][n] = f(c, n-1);
  }
  return memo[c][n];
}

int main() {
  int T, t, i;
  cin >> T;

  for (t = 1; t <= T; t++) {
    totC = 0;
    cin >> N >> B;
    P.clear(); C.clear();
    P.resize(N); C.resize(N);

    for (i = 0; i < N; i++){
      cin >> C[i] >> P[i];
      totC += C[i];
    }

    memo.clear(); memo.resize(totC+1, vector<int>(N+1, -1));

    for (int sol = totC; sol >= 0; sol--) {
      if (f(sol, N) <= B) {
        cout << "Case #" << t << ": " << sol << endl;
        break;
      }
    }
  }
}

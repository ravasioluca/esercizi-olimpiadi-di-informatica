#include <bits/stdc++.h>
using namespace std;

vector<int> C, P;
vector<vector<int>> memo;

using namespace std;

int f(int c, int n) {
  if (c == 0) return 0;
  if (n == 0) return 1000000001;

  if (memo[c][n] == -1) {
    if (C[n - 1] <= c) {
      memo[c][n] = min(
        f(c - C[n - 1], n - 1) + P[n-1],
        f(c, n - 1));
    } else {
      memo[c][n] = f(c, n - 1);
    }
  }

  return memo[c][n];
}

int main() {
  int T, t, i;
  int N, B;
  int tot_cores = 0;
  cin >> T;

  for (t = 1; t <= T; t++) {
    tot_cores = 0;

    cin >> N >> B;
    
    C.resize(N);
    P.resize(N);
    for (i = 0; i < N; i++) {
      cin >> C[i] >> P[i];
      tot_cores += C[i];
    }
    memo.clear(); memo.resize(tot_cores + 1, vector<int>(N + 1, -1));

    for (int sol = tot_cores; sol >= 0; sol--) {
      if (f(sol, N) <= B) {
        cout << "Case #" << t << ": " << sol << endl;
        break;
      }
    }

    // RISOLVI QUI IL PROBLEMA!!

  }
}

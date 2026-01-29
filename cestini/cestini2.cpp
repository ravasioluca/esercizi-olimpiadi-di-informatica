#include <bits/stdc++.h>

using namespace std;

void solve(int t) {
  int N, M, Q;
  cin >> N >> M >> Q;

  string S;
  cin >> S;

  vector<vector<char>> C(M);
  for(char c: S) C[0].push_back(c);
  for(auto c: C) c.reserve(N);

  string risposta;

  for (int i = 0; i < Q; i++) {
    char type;
    int a, b;
    cin >> type >> a >> b;

    if (type == 's') {
      C[b].push_back(C[a].back());
      C[a].pop_back();
    } else {
      risposta.push_back(C[a][b]);
    }
  }

  cout << "Case #" << t << ": " << risposta << endl;
}

int main() {
  // se preferisci leggere e scrivere da file
  // ti basta decommentare le seguenti due righe:

  // freopen("input.txt", "r", stdin);
  // freopen("output.txt", "w", stdout);

  int T;
  cin >> T;

  for (int t = 1; t <= T; t++) {
    solve(t);
  }

  return 0;
}

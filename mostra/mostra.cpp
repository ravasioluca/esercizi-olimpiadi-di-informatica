#include <bits/stdc++.h>

using namespace std;

const int oo = numeric_limits<int>::max();

const int MAXN = 1000;
const int MAXM = 1000;

//cout vector
template <typename T>
ostream& operator<<(ostream& o, const vector<T>& v){
    o << "[ ";
    for(auto i: v){
        o << i << " ";
    }
    o << "]";
    return o;
};

int solve() {
  int N, M;
  cin >> N >> M;

  int risposta = 0;  // memorizza qui la risposta
  vector<int> V(N), G(M);

  int min_tur = oo;
  for (int i=0; i<N; i++) {
    cin >> V[i];
    if(V[i] < min_tur) min_tur = V[i];
  }
  for (int i=0; i<M; i++) {
    cin >> G[i];
    if(G[i] <= min_tur){
      M--; i--;
    }
  }
  if(G[M-1] == 0) G.pop_back();

  vector<int> memo(N);
  vector<int> mxs(N+1);
  vector<int> old_mxs(N+1);

  for(int v=N-1; v>=0; v--){
    memo[v] = G[M-1] > V[v];
    mxs[v] = max(memo[v], mxs[v+1]);
  }

  // cerr << memo << endl;
  int last = 0;

  for(int g=M-2; g>=0; g--){
    // cerr << "current g " << G[g] << endl;
    old_mxs = mxs;
    for(int v=N-1; v>=0; v--){
      last = memo[v];
      memo[v] = (G[g] > V[v]);
      if(v != N-1) memo[v] += old_mxs[v+1];
      memo[v] = max(memo[v], last);

      mxs[v] = max(mxs[v], memo[v]);
      mxs[v] = max(mxs[v], mxs[v+1]);
    }
  // cerr << memo << endl;
  }
  // cerr << endl << mxs << endl;
  // cerr << "----------" << endl;

  return mxs[0] + N;
}

int main() {
  // se preferisci leggere e scrivere da file
  // ti basta decommentare le seguenti due righe:

  //freopen("input.txt", "r", stdin);
  freopen("output.txt", "w", stdout);

  int T, t;
  cin >> T;

  for (t = 1; t <= T; t++) {
      cout << "Case #" << t << ": " << solve() << endl;
  }
}

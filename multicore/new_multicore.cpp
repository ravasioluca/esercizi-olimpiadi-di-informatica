#include <bits/stdc++.h>
using namespace std;

int N, B, totC;
vector<int> P, C;
vector<vector<int>> memo;

int f(int c){
  vector<vector<int>> V(2, vector<int>(c+1, 1e9));
  V[0][0] = 0;
  V[1][0] = 0;
  for(int n=0; n<N; n++){
    for(int i=1; i<=c; i++){
      if(C[n] > i) V[n%2][i] = V[(n+1)%2][i];
      else V[n%2][i] = min(V[(n+1)%2][i-C[n]] + P[n], V[(n+1)%2][i]);
    }
  }

  for(int i=c; ; i--)
    if(V[(N-1)%2][i] <= B) return i;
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

    // cout << C << endl;
    // cout << P << endl;

    memo.clear(); memo.resize(totC+1, vector<int>(N+1, -1));
    cout << "Case #" << t << ": " << f(totC) << endl;
  }
}

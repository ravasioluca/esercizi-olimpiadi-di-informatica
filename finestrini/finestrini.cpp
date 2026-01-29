#include <bits/stdc++.h>
#define state 2 + r - l
#define ch_l rec(i+1, 0, l+1) + L[i]
#define ch_r rec(i+1, r+1, 0) + R[i]
using namespace std;

vector<int> L, R;
vector<vector<int>> memo;
int N;

int rec(int i, int r, int l){
  if(i==N) return 0;
  if(memo[i][state] != -1) return memo[i][state];

  if(r == 2) memo[i][state] = ch_l;
  else if(l == 2) memo[i][state] = ch_r;
  else memo[i][state] = min(ch_r, ch_l);

  return memo[i][state];
}


void solve(int t) {
  cin >> N;

  L.clear(); R.clear();
  L.resize(N); R.resize(N);

  memo.clear(); memo.resize(N, vector<int>(5, -1));

  for (int i = 0; i < N; i++)
  {
    cin >> L[i] >> R[i];
  }

  int risposta = rec(0, 0, 0);

  cout << "Case #" << t << ": " << risposta << "\n";
}

int main() {
  int T;
  cin >> T;

  for (int t = 1; t <= T; t++) {
    solve(t);
  }

  return 0;
}

#include <bits/stdc++.h>
#define ll long long
#define pb push_back
using namespace std;

void solve(int t) {
  int N, K;
  cin >> N >> K;

  vector<int> C(N);
  for (int i = 0; i < N; i++)
    cin >> C[i];
  
  int result;

  sort(C.begin(), C.end(), greater<>());

  if(N == K)
    result = 0;
  else if(K == 1)
    result = C[0] - C[N-1];
  
  vector<int> delta;
  for(int i = 0; i<N; i++)
    delta.pb(C[max(i-1, 0)] - C[i]);
  
  sort(delta.begin(), delta.end());
  delta.erase(delta.end()-K+1, delta.end());
  
  result = accumulate(delta.begin(), delta.end(), 0);
  cout << "Case #" << t << ": " << result << "\n";
}

int main() {
  int T;
  cin >> T;
  for (int t = 1; t <= T; t++) {
    solve(t);
  }

  return 0;
}

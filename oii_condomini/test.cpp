#include <bits/stdc++.h>
using namespace std;

#define ll long long

int sbugiarda(int N, vector<int> H) {
  vector<ll> D1(N, 1), D2(N, 1);
  vector<ll> st;
  st.reserve(N);

  for (int i = 0; i < N; i++) {
    while (!st.empty() && H[st.back()] <= H[i]) {
      D1[i] = max(D1[i], D1[st.back()] + 1);
      st.pop_back();
    }
    st.push_back(i);
  }

  st.clear();
  for (int i = N - 1; i >= 0; i--) {
    while (!st.empty() && H[st.back()] <= H[i]) {
      D2[i] = max(D2[i], D2[st.back()] + 1);
      st.pop_back();
    }
    st.push_back(i);
  }

  ll ans = 0;
  for (int i = 0; i < N; i++) {
    ans = max(ans, D1[i] + D2[i] - 1);
  }
  return ans;
}


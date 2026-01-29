#include <bits/stdc++.h>

using namespace std;

int main() {
  int T, t;
  cin >> T;

  for (t = 1; t <= T; t++) {
    int N, F, C;
    
    cin >> N >> F >> C;


    cout << "Case #" << t << ": " << N/F << " " << (N%F)/C << endl;
  }
}

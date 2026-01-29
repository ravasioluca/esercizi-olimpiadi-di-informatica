#include <bits/stdc++.h>

using namespace std;

void solve(int t) {
  int N1, N2, N3, N4;
  cin >> N1 >> N2 >> N3 >> N4;

  int M;
  cin >> M;

  string F1, F2, F3, F4;
  cin >> F1 >> F2 >> F3 >> F4;

  array<int, 4> r;
  array<string, 3> A = {F2, F3, F4};

  for(int i=0; i<(N1-M); i++){
    string sub = F1.substr(i, M);
    r[0] = i;
    bool failed = false;
    for(int j=0; j<3; j++){
      r[j+1] = A[j].find(sub);
      if(r[j+1]== -1){
        failed = true;
        break;
      }
    }
    if(not failed) break;

  }

  cout << "Case #" << t << ": " << r[0] << " " << r[1] << " " << r[2] << " " << r[3] << endl;
}

int main() {
    // le seguenti due righe possono essere utili per leggere e scrivere da file

    //freopen("input.txt", "r", stdin);
    //freopen("output.txt", "w", stdout);

    int T;
    cin >> T;

    for (int t = 1; t <= T; t++) {
        solve(t);
    }
}

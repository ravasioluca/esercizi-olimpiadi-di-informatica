#include <bits/stdc++.h>

using namespace std;



//cout vector
ostream& operator<<(ostream& o, const vector<int>& v){
    o << "[ ";
    for(auto i: v){
        o << i << " ";
    }
    o << "]";
    return o;
};

//cout vector
ostream& operator<<(ostream& o, const vector<vector<int>>& v){
    for(auto i: v){
        o << i << "\n";
    }
    o << "\n";
    return o;
};

void solve(int t) {
  int N, M, K, A, B;
  cin >> N >> M >> K >> A >> B;

  vector<vector<int>> input(N, vector<int>(M));
  int x, y;
  for (int i = 0; i < K; i++) {
    cin >> x >> y;
    input[x][y] += 1;
  }
  // cout << input << endl;

  for(int y=0; y<N; y++){
    for(int x=0; x<M; x++){
      if(x > 0)
        input[y][x] += input[y][x-1];

      if(y > 0)
        input[y][x] += input[y-1][x];

      if((x > 0) and (y > 0))
        input[y][x] -= input[y-1][x-1];
    }
  }

  // cout << input << endl;

  int minimum = numeric_limits<int>::max();
  for(int y=(A-1); y<N; y++){
    for(int x=(B-1); x<M; x++){
      int val = 0;
      val += input[y][x];

      if((x-B) >= 0)
        val -= input[y][x-B];

      if((y-A) >= 0)
        val -= input[y-A][x];

      if(((y-A) >= 0) and ((x-B) >= 0))
        val += input[y-A][x-B];

      if(val < minimum){
        minimum = val;
      }

    }
  }

  cout << "Case #" << t << ": " << minimum << "\n";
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

#include <bits/stdc++.h>
#define pb push_back
#define f first
#define s second
using namespace std;

struct perc{
  int len;
  pair<int, int> est;

  perc(pair<int, int> est, int len=0): est(est), len(len){}
  perc(){}
};

void solve(int t) {
  int N, M, X, Y;
  cin >> N >> M;
  cin >> X >> Y;

  int fr, to; char l;
  vector<vector<pair<int, char>>> AL(N);
  for (int i = 0; i < M; i++) {
    cin >> fr >> to >> l;
    AL[fr].pb({to, l});
    AL[to].pb({fr, l});
  }

  queue<perc> Q;
  set<pair<int, int>> oldp;
  Q.push(perc({X, Y}));
  perc curr;
  while(not Q.empty()){
    curr = Q.front(); Q.pop();
    for(pair<int, char> n1: AL[curr.est.f]){
      for(pair<int, char> n2: AL[curr.est.s]){
        if(n1.s != n2.s) continue;
        if(oldp.count({n1.f, n2.f}) > 0) continue;
        if(n1 == n2){
          cout << "Case #" << t << ": " << curr.len + 2 << "\n";
          return;
        }else if(n2.f == curr.est.f and n1.f == curr.est.s){
          cout << "Case #" << t << ": " << curr.len + 1 << "\n";
          return;
        }else{
          Q.push(perc({n1.f, n2.f}, curr.len + 2));
        }
      }
    }
    oldp.insert(curr.est);
  }

  cout << "Case #" << t << ": -1\n";
}

int main() {
  int T;
  cin >> T;

  for (int t = 1; t <= T; t++) {
    solve(t);
  }

  return 0;
}

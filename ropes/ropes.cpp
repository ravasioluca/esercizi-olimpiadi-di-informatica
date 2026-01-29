#include <bits/stdc++.h>
#define d(x)
using namespace std;

// constraints
#define MAXN 100000

// input data
int N, i;
int P[MAXN], T[MAXN];

int cordify(int n, vector<vector<pair<int, int>>> &tree){
  if(not tree[n].size()) return 0;
  int mx = max_element(tree[n].begin(), tree[n].end(), [](pair<int, int> a, pair<int, int> b){return a.second < b.second;}) -> second;
  bool unfound = true;
  int sum = 0;
  for(auto conn: tree[n]){
    d(conn.first);
    if(conn.second == mx and unfound){
      unfound = false;
    }else{
      sum += conn.second;
    }
    sum += cordify(conn.first, tree);
  }
  return sum;

}

int main() {
  freopen("input.txt", "r", stdin);
  freopen("output.txt", "w", stdout);
  cin >> N;
  for(i=0; i<N; i++)
    cin >> P[i];
  for(i=0; i<N; i++)
    cin >> T[i];

  vector<vector<pair<int, int>>> tree(N+1);

  for(i=0; i<N; i++)
    tree[P[i]].push_back({i+1, T[i]});

  cout << cordify(0, tree) << endl;
  return 0;
}

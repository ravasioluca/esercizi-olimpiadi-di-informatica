#include <bits/stdc++.h>
#define d(x) cerr << __LINE__ << ": " << #x << " = " << x << endl

using namespace std;
const int oo = numeric_limits<int>::max();

typedef pair<int,int> ii;
typedef vector<ii> vii;
typedef vector<int> vint;
typedef vector<vii> mii;
typedef vector<vint> mint;


//cout pair<int, int>
ostream& operator<<(ostream& o, const pair<int, int>& v){
  o << "(" << v.first << ", " << v.second << ")";
  return o;
};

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

void solve(int t) {
  int N, A, B;
  cin >> N >> A >> B;

  queue<ii> q = {};
  vector<int> distanze(N, oo);

  int sb;
  for (int i = 0; i < A; i++) {
    cin >> sb;
    q.push({sb, 1});
    distanze[sb] = 1;
  }

  mint graph(N);

  int n1, n2;
  for (int i = 0; i < B; i++) {
    cin >> n1 >> n2;
    graph[n1].push_back(n2);
    graph[n2].push_back(n1);
  }

  int idx; // memorizza qui l'indice della lampadina
  int num = 1; // memorizza qui il numero di interruttori

  ii curr;
  while(not q.empty()){
    ii curr = q.front();
    q.pop();
    for(auto i: graph[curr.first]){
      if(distanze[i] > (curr.second + 1)){
        distanze[i] = curr.second +1;
        q.push({i, distanze[i]});
        if(distanze[i] > num){
          num = distanze[i];
          idx = i;
        }
      }
    }
  }

  cout << "Case #" << t << ": " << idx << " " << num << "\n";
}

int main() {
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);

    int T;
    cin >> T;

    for (int t = 1; t <= T; t++) {
        solve(t);
    }

    return 0;
}

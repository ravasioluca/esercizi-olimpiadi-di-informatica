#include<bits/stdc++.h>
using namespace std;

#define f first
#define s second
#define pb push_back
#define rb pop_back

typedef long long ll;
typedef long long unsigned llu;
typedef ll num;

const num oo = numeric_limits<num>::max();
typedef pair<num, num> ii;
typedef vector<num> vi;
typedef vector<vi> mi;

#define deb(x) cerr << __LINE__ << ": " << #x << " = " << x << endl

int main(){
  ios_base::sync_with_stdio(false);
  cin.tie();
  ifstream cin("input.txt");
  ofstream cout("output.txt");
  int N, M;
  cin >> N >> M;

  int s = sqrt(N);

  vector<deque<int>> D;
  for(int i=0; i<N; i+=s){
    D.push_back({});
    for(int j=0; j<s and i+j<N; j++){
      D.back().push_back(i+j);
    }
  }

  char com;
  int a, b;
  while(M--){

    cin >> com;
    if(com == 'c'){
      cin >> a;
      deque<int> q = D[a/s];
      deque<int> mem = {};

      for(int i=0; i<=(a%s); i++){
        mem.push_back(q.front());
        q.pop_front();
      }

      cout << mem.back() << " ";

      for(int i=0; i<=(a%s); i++){
        q.push_front(mem.back());
        mem.pop_back();
      }

    }else{
      cin >> a >> b;
      if(a==b) continue;
      deque<int> q = D[a/s];
      deque<int> mem = {};

      for(int i=0; i<=(a%s); i++){
        mem.push_back(q.front());
        q.pop_front();
      }

      int to_move = mem.back();
      mem.pop_back();

      for(int i=0; i<(a%s); i++){
        q.push_front(mem.back());
        mem.pop_back();
      }

      D[a/s] = q;

      b -= (a/s == b/s and a < b) or a > b;
      q = D[b/s];

      for(int i=0; i<=(b%s); i++){
        mem.push_back(q.front());
        q.pop_front();
      }

      q.push_front(to_move);

      for(int i=0; i<=(b%s); i++){
        q.push_front(mem.back());
        mem.pop_back();
      }
      D[b/s] = q;

      if(a < b){
        for(int i=a/s; i<(b/s); i++){
          D[i].push_back(D[i+1].front());
          D[i+1].pop_front();
        }
      }else{
        for(int i=b/s; i<(a/s); i++){
          D[i+1].push_front(D[i].back());
          D[i].pop_back();
        }
      }

    }
  }
  cout << endl;


}


#include<bits/stdc++.h>
using namespace std;

#define f first
#define s second

#define ll long long
#define llu long long unsigned
#define oo INT_MAX;

#define pb push_back
#define rb pop_back

#define d(x) cerr << __LINE__ << ": " << #x << " = " << x << endl

typedef pair<int, int> ii;
typedef vector<int> vi;
typedef vector<vi> mi;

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
struct DSU{
  vector<int> V;
  vector<int> S;
  DSU(ll size){
    V = vector<int>(size, -1);
    S = vector<int>(size, 1);
  }

  int find_set(int i){
    if(V[i] == -1) return V[i] = i;
    if(V[i] == i) return i;
    else return V[i] = find_set(V[i]);
  }

  void connect(int a, int b){
    a = find_set(a);
    b = find_set(b);
    if(a == b) return;
    if(S[a] < S[b]) swap(a, b);

    V[b] = V[a];
    S[a] += S[b];
  }
};

vector<ii> sort(vi &W, int M){
  vector<ii> res(M);

  int max = *max_element(W.begin(), W.end());
  vi CV(max+1);

  for(int w: W) CV[w] += 1;

  ll tot = 0;
  for(auto &cv: CV){
    cv = (tot += cv);
  }

  for(int i=0; i<M; i++){
    int w = W[i];
    res[CV[w] -= 1] = {w, i}; 
  }

  reverse(res.begin(), res.end());

  return res;
}

int progetta(int N, int M, int K, vector<int> &A, vector<int> &B, vector<int> &W){
	DSU set(N);

  vector<ii> V = sort(W, M);

  ll unsigned res = 0;
  N -= K;

  for(int i=0; i<M & N > 0; i++){
    ii curr = V[i];
    int a = set.find_set(A[curr.s]-1);
    int b = set.find_set(B[curr.s]-1);
    if(a != b){
      set.connect(a, b);
      res += curr.f;
      N--;
    }
  }
  return res;
}



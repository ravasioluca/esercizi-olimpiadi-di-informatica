#include<bits/stdc++.h>
#include "couts.cpp"
using namespace std;

#define f first
#define s second
#define pb push_back
#define rb pop_back

typedef long long ll;
typedef long long unsigned llu;
typedef int num;

const num oo = numeric_limits<num>::max();
typedef pair<num, num> ii;
typedef vector<num> vi;
typedef vector<vi> mi;

#define deb(x) cerr << __LINE__ << ": " << #x << " = " << x << endl

int organizza(int N, int X, int Y, vector<int> A, vector<int> B){
  num M = 0;
  list<ii> V;
  for(int a: A){
    if(X <= a and a <= Y) V.push_back({a, -1});
    else if(a < X){
      // deb(a);
      N -= 1;
    }
  }
  for(int b: B){
    if(X <= b+1 and b+1 <= Y) V.push_back({b+1, 1});
    else if(b+1 < X){
      // deb(b);
      N += 1;
    }
  }

  V.sort();

  for(auto i=next(V.begin()); i!=V.end(); i++){
    if(prev(i) -> f == i -> f){
      prev(i) -> s += i -> s;
      auto p = prev(i);
      V.erase(i);
      i = p;
    }
  }
  // deb(N);
  // cout << V << endl;

  num c = N;
  for(ii e: V){
    c += e.s;
    M = max(M, c);
  }

  return M;
}


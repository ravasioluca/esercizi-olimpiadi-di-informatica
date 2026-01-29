#include<bits/stdc++.h>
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
#define M (int)(1e9 +7)

int fast_exp(ll a, ll b){
  ll res = 1;
  
  while(b > 0){
    if(b & 1) res *= a;
    a *= a;
    a %= M;
    res %= M;
    b >>= 1;
  }

  return res;
}
vector<int> execute(int N, int K, int D, vector<int> A){
  vi B(N, 1);
  int p = 0;
  ll res;

  int rep;
  if(D != 0) rep=lcm(D, N)/D;
  else rep = 0;
  for(int i=0; i<rep; i++){
    for(int j=0; j<gcd(D, N); j++){
      res = (ll)B[j] * (ll)A[(N + j + p) % N];
      res %= M;
      B[j] = res;
    }
    p = (N + p - D) % N;
  }
  if(rep != 0){
    for(int j=gcd(D, N); j<N; j++){
      B[j] = B[j%gcd(D, N)];
    }
  }

  if(rep != 0){
    int esp = K/rep;
    for(int j=0; j<N; j++){
      B[j] = fast_exp(B[j], esp);
    }

    K %= rep;
  }

  p=0;

  for(int i=0; i<K; i++){
    for(int j=0; j<N; j++){
      res = (ll)B[j] * (ll)A[(N + j + p) % N];
      res %= M;
      B[j] = res;
    }

    p = (N + p - D) % N;
  }
  return B;
}

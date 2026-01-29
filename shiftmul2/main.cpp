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
#define mod_div(a, b) mod_inv(b, M)*a%M

// a > b
ii bezout(ll a, ll b){
  if(a%b == 1) return {1, -a/b};
  ii id = bezout(b, a%b);

  return {id.s, id.f-(a/b)*id.s};
}

ll mod_inv(ll n, int mod){
  ii b = bezout(n, mod);
  return (b.f+mod)%mod;
}

ll fast_exp(ll a, ll b){
  ll res = 1;
  
  while(b > 0){
    if(b & 1) res *= a;
    a *= a;
    a %= M; res %= M;
    b >>= 1;
  }

  return res;
}

vector<int> execute(const int N, int K, const int D, vector<int> A){
  vi B(N, 1);
  int pos = 0;
  ll res;
  const ll GCD = gcd(D, N);

  //How long is a repetition
  ll rep;
  if(D != 0) rep=N/GCD;
  else rep = 1;

  mi mem(rep, vi(GCD, 1));


  for(ll i=0; i<rep; i++){
    for(ll j=0; j<GCD; j++){
      res = mem[max(i-1, 0LL)][j] * (ll)A[(j + pos) % N];
      res %= M;
      mem[i][j] = res;
    }
    pos = (N + pos - D) % N;
  }

  for(ll j=0; j<N; j++){
    B[j] = mem[rep-1][j%GCD];
  }

  ll esp = K/rep;
  for(ll j=0; j<N; j++){
    B[j] = fast_exp(B[j], esp);
  }

  K %= rep;
  if(!D) return B;
  if(!K) return B;

  ll inv = mod_inv(D/GCD, N/GCD);
  
  vi idx(N);
  for(ll i=N/GCD; i>0; i--){
    for(ll j=0; j<GCD; j++){
      idx[(N/GCD - i)*GCD + j] = inv*i%rep;
    }
  }
  
  for(ll j=0; j<N; j++){
    res = B[j];
    res *= mem[min(idx[j]+K-1, N/gcd(N, D)-1)][j%GCD];
    res %= M;

    if(idx[j]+K-1 >= N/GCD){
      res *= mem[(idx[j]+K-1)%(N/GCD)][j%GCD];
      res %= M;
    }
    if(idx[j] > 0){
      res = mod_div(res, mem[idx[j] - 1][j%GCD]);
    }
    B[j] = res;
  }
  return B;
}

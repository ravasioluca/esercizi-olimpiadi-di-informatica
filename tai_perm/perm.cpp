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

typedef pair<int,int> ii;
typedef vector<ll> vi;
typedef vector<vi> mi;
#define M 1000000007

int trova(int N){
  vi V = {0, 1, 2, 6};
  vi F = {1, 1, 2, 6};
  ll size = 3;
  while(size < N){
    F.pb(F[size] * ((size+1) % M) % M);
    V.pb((F[size+1] + V[size]) % M);
    size++;
  }
  return V[N];
}


#include<bits/stdc++.h>

#define ll long long

using namespace std;

typedef vector<ll> vi;
typedef vector<vector<ll>> mi;

const double pi_greek = 3.14159265358979;

const ll oo = numeric_limits<ll>::max();
const ll moo = numeric_limits<ll>::min();

int main(){
  int N;
  cin >> N;

  vector<bool> ERAT(N+1);

  ll primes = 0;

  for(int i=2; i<=N; i++){
    if(ERAT[i] == 0){
      primes++;
      ll j=i;
      while(j<=N){
        ERAT[j] = 1;
        j += i;
      }
    }
  }

  cout << primes << endl;
  return 0;
}

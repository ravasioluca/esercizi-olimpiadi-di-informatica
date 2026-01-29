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

ll rec(ll N){
  if(N == 1) return 1;

  if(N % 2) return 2*rec(N/2) + 1;
  else return 2*rec(N/2) - 1;
}

int main(){
  ll Q, N;
  cin >> Q;
  while(Q--){
    cin >> N;
    cout << rec(N) << endl;
  }
}


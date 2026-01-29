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
  ll N;
  cin >> N;

  ll ans = 1;

  int d=2;

  while(N > 1){
    if(N % d == 0){
      cout << "ANS *= " << d+1 << endl;
      cout << "N /= " << d << endl;
      ans *= (d+1);
      N /= d;
    }
    else d++;
  }

  cout << ans << endl;

}


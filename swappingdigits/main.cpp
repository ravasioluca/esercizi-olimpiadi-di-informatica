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

int tc(){
  string N;
  cin >> N;

  if(N.length() < 2) return -1;

  char f = N[N.length()-2];
  char s = N[N.length()-1];

  ll n0 = 0;
  ll n2 = 0;
  ll n5 = 0;
  ll n7 = 0;

  for(char c: N){
    if(c == '0') n0++;
    if(c == '2') n2++;
    if(c == '5') n5++;
    if(c == '7') n7++;
  }
  if(n0 == N.length()) return -1;

  if(f=='0' and s=='0') return 0;
  if(f=='2' and s=='5') return 0;
  if(f=='5' and s=='0') return 0;
  if(f=='7' and s=='5') return 0;

  swap(f, s);
  if(f=='0' and s=='0') return 1;
  if(f=='2' and s=='5') return 1;
  if(f=='5' and s=='0') return 1;
  if(f=='7' and s=='5') return 1;
  swap(f, s);

  if(f == '0' and n0 > 1) return 1;
  if(s == '0' and n0 > 1) return 1;

  if(s == '5' and (n2+n7) > 0) return 1;
  if(f == '2' and n5 > 0) return 1;
  if(f == '7' and n5 > 0) return 1;

  if(s == '0' and n5 > 0) return 1;
  if(f == '5' and n0 > 0) return 1;

  if(n0 > 1) return 2;
  if(n2> 0 and n5 > 0) return 2;
  if(n5>0 and n0 > 0) return 2;
  if(n7>0 and  n5 > 0) return 2;

  return -1;
}

int main(){
  ll T;
  cin >> T;
  while(T--){
    cout << tc() << endl;
  }

}


#include <bits/stdc++.h>
#define ll long long unsigned
#define d(x) cerr << __LINE__ << ": " << #x << " = " << x << endl;
#define pow(x, y) (ll)(pow(x, y)+0.01)
using namespace std;

int N, M, maxr;

void rec(char curr, ll mod, ll n=1){
  if(n>N) return;
  if(maxr < mod%M) maxr = mod%M;

  for(auto d: {3, 6, 9}){
    if(d == curr) continue;
    rec(d, mod+d*pow(10,n), n+1);
  }

}

ll occulta(int N, int M) {
  maxr=0;
  rec(0, 0, 0);

  return maxr;
}


int main() {
   ifstream cin("input.txt");
   ofstream cout("output.txt");
  int T, i;
  cin >> T;
  for (i=0; i<T; i++) {
    cin >> N >> M;
    cout << occulta(N, M) << " ";
  }
  cout << endl;

  return 0;
}

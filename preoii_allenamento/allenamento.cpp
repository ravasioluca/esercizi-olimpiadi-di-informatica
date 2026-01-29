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
typedef vector<int> vi;
typedef vector<vi> mi;

using namespace std;

long long conta(int N, vector<int> A) {
  int mul = 1;
  int res = 0;
  int last = A[0];
  for(int i = 1; i<N; i++){
    if(A[i] >= A[i]){
      res += mul * (i-mul+1);
      mul = 1;
    }else{
      mul++;
      last = A[i];
    }
  }

  mul--;

  res += mul * (N-mul+1);

  return res;
}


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

bool heights(int N, vector<int> Z, vector<int> &H) {
  for(int i=0; i<N-2; i++){
    if(Z[i] > Z[i+1]){
      if(H[i] != 0 and H[i] != Z[i]) return false;
      H[i] = Z[i];
    }else if(Z[i] < Z[i+1]){
      if(H[i+1] != 0 and H[i+1] != Z[i]) return false;
      H[i+1] = Z[i];
      if(H[i+2] != 0 and H[i+2] != Z[i+1]) return false;
      H[i+2] = Z[i+1];
    }else{
      if(H[i+1] != 0 and H[i+1] != Z[i]) return false;
      H[i+1] = Z[i+1];
    }
  }

  if(H[0] == 0) H[0] = Z[0];  

  for(int i=1; i<N-1; i++){
    if(H[i] == 0) H[i] = min(Z[i-1], Z[i]);
  }
  
  if(H[N-1] == 0) H[N-1] = Z[N-2];  

  return true;
}


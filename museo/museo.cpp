#include <bits/stdc++.h>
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

#define deb(x) cerr << __LINE__ << ": " << #x << " = " << (x) << endl

vector<int> segtree;
int seg_size;

void inizia(int N, vector<int> A) {
  seg_size = 1;
  while(seg_size < N) seg_size <<= 1;

  segtree.resize(2*seg_size, 0);
  for(int i=seg_size; i<seg_size+N; i++){
    segtree[i] = A[i-seg_size];
    // deb(A[i-seg_size]);
  }
  for(int i=seg_size-1; i>0; i--){
    segtree[i] = max(segtree[2*i], segtree[2*i+1]);
  }
}

void aggiorna(int P, int X) {
  int pos = seg_size + P;
  segtree[pos] = X;
  pos /= 2;

  while(pos != 0){
    segtree[pos] = max(segtree[2*pos], segtree[2*pos+1]);
    pos /= 2;
  }

}

int massimo(int node, int L, int R, int a, int b){
  // deb(node);
  if(L <= a and b <= R) return segtree[node];
  else if(b < L or R < a) return -1;
  else{
    return max(massimo(2*node, L, R, a, (a+b)/2), massimo(2*node +1, L, R, (a+b)/2+1, b));
  }
}

int massimo(int L, int R) {
  return massimo(1, L, R, 0, seg_size-1);
}

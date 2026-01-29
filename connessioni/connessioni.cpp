#include <bits/stdc++.h>
using namespace std;

vector<int> DSU;
vector<int> Dsize;

int zone;

void inizia(int N) {
  DSU.resize(N);
  Dsize.resize(N, 1);

  for(int i=0; i<N; i++){
    DSU[i] = i;
  }

  zone = N;
}

int get_master(int X){
  if(DSU[DSU[X]] == DSU[X]) return DSU[X];
  else{
    DSU[X] = get_master(DSU[X]);
    return DSU[X];
  }
}

int connected(int X, int Y){
  return get_master(X) == get_master(Y);
}

void cabla(int X, int Y){
  X = get_master(X);
  Y = get_master(Y);
  
  if(Dsize[Y] < Dsize[X]) swap(X, Y);

  DSU[get_master(X)] = get_master(Y);
  Dsize[Y] += Dsize[X];
}

int collega(int X, int Y) {
  if(!connected(X, Y)){
    cabla(X, Y);
    zone--;
  }

  return zone;
}

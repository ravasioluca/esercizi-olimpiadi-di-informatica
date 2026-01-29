#include<bits/stdc++.h>
using namespace std;

set<long long> autogrill = {};

void inizia() {
  return;
}

void apri(long long p) {
  autogrill.insert(p);
  return;
}

void chiudi(long long p) {
  autogrill.erase(p);
  return;
}

long long chiedi(long long p) {
  if(autogrill.size() == 0) return -1;

  auto up = autogrill.lower_bound(p);

  if(up == autogrill.end()){
    up--;
    return *up;
  }else if(up == autogrill.begin()){
    return *up;
  }
  long long old = *up;
  long long upD = abs(*up - p);
  up--;
  long long downD = abs(*up - p);

  if(upD > downD)
    return *up;
  else
    return old;
}

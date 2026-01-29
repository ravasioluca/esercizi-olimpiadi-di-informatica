#include <bits/stdc++.h>
using namespace std;

set<long long> s;
auto itr = s.begin();

void inizia() {
  return;
}

void apri(long long p) {
  s.insert(p);
  return;
}

void chiudi(long long p) {
  s.erase(p);
  return;
}

long long chiedi(long long p) {
  long long pos;
  if(s.empty()) return -1;
  else{
    itr = s.lower_bound(p);
    if(itr == s.end()){
      itr--;
      pos = *itr;
    }else if(itr == s.begin()){
      pos = *itr;
    }else{
      pos = *itr;
      long long unsigned dist = abs(*itr - p);
      itr--;
      if(dist > abs(*itr-p)){
        pos = *itr;
      }
    }
  }

    return pos;
} 
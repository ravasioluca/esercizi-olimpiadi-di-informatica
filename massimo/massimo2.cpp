#include <bits/stdc++.h>
using namespace std;

int trova_massimo(int N, vector<int> V) {
  int mx = *V.begin();
  for(auto i: V){
    if(i > mx) mx = i;
  }
  return mx;
}

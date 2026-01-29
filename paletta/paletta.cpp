#include <bits/stdc++.h>

using namespace std;

long long paletta_sort(int N, int V[]) {
  vector<int> sorted(V, V+N);
  sort(sorted.begin(), sorted.end());
  multiset<int> pari = {};
  multiset<int> dispari = {};

  for(int i=0; i<N;){
    pari.insert(V[i]); i++;
    dispari.insert(V[i]); i++;
  }

  for(int i=0; i<N;){
    auto it = pari.find(sorted[i]);
    if(it != pari.end()) pari.erase(it);
    else return -1;
    i++;

    it = dispari.find(sorted[i]);
    if(it != pari.end()) dispari.erase(it);
    else return -1;
    i++;
  }
}


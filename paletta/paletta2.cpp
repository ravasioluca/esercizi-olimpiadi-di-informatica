#include<bits/stdc++.h>
// #include"couts.cpp"
using namespace std;

struct T{
  vector<int> c;
  T(int N){c.resize(N, 0);}

  long long ps(int i){
    if(i<0) return 0;
    long long v = c[i];
    v += ps((i & (i+1)) - 1);
    return v;
  }

  void add(int i){
    c[i]++;
    if((i | (i+1)) < c.size()) add(i | (i+1));
  }
};

long long count(vector<int> V){
  int N = V.size();

  T tree(N*2+1);

  long long count = 0;

  for(int i=0; i<N; i++){
    count += i - tree.ps(V[i]);
    // cout << count << " " << tree.ps(i) << endl;
    tree.add(V[i]);
  }

  return count;
}

long long paletta_sort(int N, int V[]) {
  for(int i=0; i<N; i++){
    if((i - V[i])%2 != 0){
      return -1;
    }
  }

  vector<int> pari;
  vector<int> dispari;

  for(int i=0; i<N; i++){
    if(i%2) dispari.push_back(V[i]);
    else pari.push_back(V[i]);
  }

   // cout << pari << endl;
   // cout << dispari << endl;
  return count(pari) + count(dispari);
}


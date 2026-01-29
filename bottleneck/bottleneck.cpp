#include<bits/stdc++.h>
using namespace std;

const int oo = numeric_limits<int>::max();

int Analizza(int N, int M, int W, int L, int arco_da[], int arco_a[], int capacita[], int R, int C) {
  vector<vector<pair<int, int>>> graph(N);
  int minimo = oo;
  W--; L--;
  for(int i=0; i<M; i++){
    graph[arco_da[i]-1].push_back({arco_a[i]-1, capacita[i]});;
    graph[arco_a[i]-1].push_back({arco_da[i]-1, capacita[i]});;
  }

  vector<bool> esplorati(N);
  unordered_map<int, int> new_esplorati = {};
  queue<pair<int, int>> frontiera;
  frontiera.push({W, oo});

  pair<int, int> curr;
  int size, i;
  bool to_break = false;
  while(true){
    size = frontiera.size();
    for(i=0; i<size; i++){
      curr = frontiera.front();
      frontiera.pop();

      for(auto n: graph[curr.first]){
        if(not esplorati[n.first]){
          if(n.first == L){
            to_break = true;
            minimo = min({minimo, min(curr.second, n.second)});
          }else{
            if(not to_break){
              if(new_esplorati.count(n.first) > 0){
                new_esplorati[n.first] = min(min(curr.second, n.second), new_esplorati[n.first]);
              }else{
                new_esplorati[n.first] = min(curr.second, n.second);
              }
            }
          }
        }
      }
    }
    if(to_break) break;
    for(auto n: new_esplorati){
      esplorati[n.first] = true;
      frontiera.push(n);
    }
    new_esplorati.clear();
  }
  return minimo;
}

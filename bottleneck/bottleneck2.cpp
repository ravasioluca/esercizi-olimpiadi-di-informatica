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

  if(R != -1){
    pair<int, int> posW = {W%C, W/C};
    pair<int, int> posL = {L%C, L/C};

    int min_arch = oo;

    pair<int, int> start = {min(posW.first, posL.first), min(posW.second, posL.second)};
    pair<int, int> end = {max(posW.first, posL.first), max(posW.second, posL.second)};

    // cerr << "Start: " << start.first + 1<< " " << start.second + 1 << endl;
    // cerr << "End: " << end.first + 1 << " " << end.second + 1 << endl;
    for(int i=start.first; i<=end.first; i++){
      for(int j=start.second; j<=end.second; j++){
        // cerr << "Iter: " << i + 1 << " " << j + 1 << " " << C*j + i << endl;
        for(auto n: graph[C*j + i]){
          if(n.first > (C*j + i) and n.first <= max(L, W) ){
            // cerr << n.first << endl;
            min_arch = min(min_arch, n.second);
          }
        }
      }
    }
    return min_arch;
  }else{
    vector<pair<bool, bool>> esplorati(N);
    set<pair<int, bool>> new_esplorati = {};
    // Number of node, min_weight, bool source
    queue<tuple<int, int, bool>> frontiera;
    frontiera.push({W, oo, 0});
    frontiera.push({L, oo, 1});
    esplorati[0] = {1, 0}; esplorati[N-1] = {1, 1};

    tuple<int, int, bool> curr;
    int size, i;
    bool to_break = false;
    while(true){
      size = frontiera.size();
      for(i=0; i<size; i++){
        curr = frontiera.front();
        frontiera.pop();

        for(auto n: graph[get<0>(curr)]){
          if(not (esplorati[n.first].first or to_break)){
            frontiera.push({n.first, min(get<1>(curr), n.second), get<2>(curr)});
            new_esplorati.insert({n.first, get<2>(curr)});
          }else if((esplorati[n.first].second != get<2>(curr)) or (new_esplorati.count({n.first, not get<2>(curr)})>0)){
            to_break = true;
            minimo = min({minimo, min(get<1>(curr), n.second)});
          }
        }
      }
      if(to_break) break;
      for(auto n: new_esplorati){
        esplorati[n.first] = {true, n.second};
      }
      new_esplorati.clear();
    }
  }
  return minimo;
}

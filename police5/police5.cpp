#include <bits/stdc++.h>
#define uint unsigned

using namespace std;


int main() {
  int N, M, T;
  cin >> N >> M >> T;

  // An adjacency matrix with pair containing the 
  // cost of each arc and if it 'll explode
  //                      index cost explode
  //
  //                       to     W     E
  vector<vector<pair<pair<uint, uint>,bool>>> graph(N);

  uint from, to, weight; bool explode;
  for (int i=0; i<M; i++){
    cin >> from >> to >> weight >> explode;
    graph[from].push_back({{to, weight}, explode});
  }
  const int oo = numeric_limits<uint>::max();
  vector<uint> distanze(N, oo);

  auto cmp = [](pair<uint, uint> a, pair<uint, uint> b){return a.second > b.second;};
  //                  Node  Dist
  priority_queue<pair<uint, uint>, vector<pair<uint, uint>>, decltype(cmp)> que(cmp);
  que.push({0, 0});
  uint result = oo;

  pair<uint, uint> curr;
  while(not que.empty()){
    curr = que.top();
    que.pop();

    if(curr.second > distanze[curr.first]) continue;
    if(curr.first == (N-1)){
      result = curr.second;
      break;
    }
    for(auto n: graph[curr.first]){
      //consider >=
      if(((curr.second + n.first.second) > T) and n.second) continue;
      if(distanze[n.first.first] > (curr.second + n.first.second)){
        // if((n.first.first == 184) and (curr.first)
        distanze[n.first.first] = curr.second + n.first.second;
        // cout << "From " << curr.first << " go to " << n.first.first << " at cost " << distanze[n.first.first] << endl;
        que.push({n.first.first, distanze[n.first.first]});
      }
    }


  }

  if(result != oo) cout << result << endl;
  else cout << "-1" << endl;
  return 0;
}

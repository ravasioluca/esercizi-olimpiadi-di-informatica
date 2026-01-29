#include<bits/stdc++.h>

using namespace std;

template <typename T>
ostream& operator<<(ostream& o, const vector<T>& v){
  for(auto i: v){
    o << i << " ";
  }
  return o;
};

int main(){
  freopen("input.txt", "r", stdin);
  freopen("output.txt", "w", stdout);

  int N, M;
  cin >> N >> M;

  // Lista di adiacenza
  vector<vector<int>> graph(N);

  // Vettore bidimensionale di memorizzazione dei nodi visitati (una dimensione 
  // per il numero del nodo, una per lo stato in cui è stato visitato)
  vector<array<int, 2>> visited(N, {-1, -1});
  set<array<int, 3>> new_visited;

  //Conversione lista di archi - lista di adiacenza
  int u, v;
  for(int i=0; i<N; i++){
    cin >> u >> v;
    graph[u].push_back(v);
    graph[v].push_back(u);
  }

  // BFS (Ho visto post nel forum che usavano anche una DFS,
  // ma credo sia equivalente...)
  queue<pair<int, bool>> F;
  F.push({0, false});

  pair<int, bool> curr;
  bool finished = false;
  while(not finished){

    int size = F.size();

    for(int i=0; i<size; i++){
      curr = F.front();
      F.pop();

      for(auto n: graph[curr.first]){
        if(visited[n][not curr.second] == -1){
          if(n == 0){
            if(curr.second){
              continue;
            }else{
              finished = true;
              visited[0][1] = curr.first;
            }
          }
          new_visited.insert({n, not curr.second, curr.first});
          F.push({n, not curr.second});
        }
      }
    }

    for(auto e: new_visited){
      visited[e[0]][e[1]] = e[2];
    }

  }

  // Facciamo un backtracing dal nodo 0 visitato in stato SRULP!
  vector<int> data;

  curr = {0, true};

  do{
    curr = {visited[curr.first][curr.second], not curr.second};
    data.push_back(curr.first);
  }while(curr.first or curr.second);

  cout << data.size() << endl;

  // stampiamo
  cout << "0" << " ";
  cout << data << endl;
}

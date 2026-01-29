#include <bits/stdc++.h>
using namespace std;

#define inf 1e9 + 5

using ii = pair<int, int>;

int n = 0, m = 0;

struct Node {
  int x, y;
  Node(int _x, int _y) : x(_x), y(_y) {}

  int dist(Node a) { // calcola la distanza da un nodo all'altro
    int dx = abs(x - a.x), dy = abs(y - a.y), t = (dx == 0 || dy == 0) - 1;
    return (dx + dy + t) / 2;
  }

  int min_left_bottom() { // restituisce il minimo tra la distanza dal bordo sinistro 
    // e la distanza dal bordo sotto
    return min(n - x - 1, y);
  }

  int min_top_right() {
    return min(x, n - y - 1);
  }
};

int alzati(int N, int M, int X[], int Y[]) {
  n = N; m = M;

  vector<Node> nodes;
  for(int i = 0; i < M; ++i)
    nodes.emplace_back(X[i], Y[i]);


  // dijkstra variante: minimizzo il peso massimo di un arco in un cammino da 
  // - bordo sinisto a bordo sopra/destro
  // - bordo sotto a bordo sopra/destro
  vector<int> dist(M, inf);
  vector<bool> visited(M, false);

  for(int i = 0; i < M; ++i) { // multiple source
    dist[i] = nodes[i].min_left_bottom();
  }

  while(true) {
    ii curr = {INT_MAX, INT_MAX};
    for(int i=0; i<M; i++){
      if(visited[i]) continue;
      else curr = min(curr, {dist[i], i});
    }

    if(curr.first == INT_MAX) break;
    visited[curr.second] = true;

    for(int next = 0; next < M; ++next) {
      if(next == curr.second) continue;
      int w = nodes[curr.second].dist(nodes[next]);

      int d = max(dist[curr.second], w);
      if(d < dist[next]) {
        dist[next] = d;
      }
    }
  }

  int ans = INT_MAX;
  for(int i = 0; i < M; ++i) {
    ans = min(max(dist[i], nodes[i].min_top_right()), ans);
  }
  return ans - 1;
}

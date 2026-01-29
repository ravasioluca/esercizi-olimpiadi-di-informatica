#include <bits/stdc++.h>
#define INF 1e9

using namespace std;

struct Node {
  int u, v;
  Node(int _u, int _v): u(_u), v(_v) {};
  Node(){};
};

struct Graph {
  int n;
  vector<vector<int>> dist;
  vector<vector<vector<Node>>> adj;

  Graph(int _n): n(_n) {
    adj.assign(n, vector<vector<Node>>(n));
    dist.assign(n, vector<int>(n, INF));
  }

  void add_edge(Node x, Node y) {
    adj[x.u][x.v].push_back(y);
    adj[y.u][y.v].push_back(x);
  }

  vector<Node> adj_list(Node x) {
    return adj[x.u][x.v];
  }

  int get_dist(Node x) {
    return dist[x.u][x.v];
  }

  void set_dist(Node x, int d) {
    dist[x.u][x.v] = d;
  }
};

void BFS(Node source, Graph& graph) {
  queue<Node> Q;
  graph.set_dist(source, 0);
  Q.push(source);

  Node curr;
  while (!Q.empty()) {
    curr = Q.front();
    Q.pop();

    for (Node n : graph.adj_list(curr)) {
      if (graph.get_dist(n) != INF) continue;
      graph.set_dist(n, graph.get_dist(curr) + 1);
      Q.push(n);
    }
  }
}

void solve(int t) {
  int N, M, X, Y;
  cin >> N >> M;
  cin >> X >> Y;

  vector<int> A(M), B(M);
  vector<char> L(M);
  for (int i = 0; i < M; i++)
    cin >> A[i] >> B[i] >> L[i];

  Graph graph(N);
  for (int i = 0; i < M; i++) {
    for (int j = 0; j < M; j++) {
      if (L[i] != L[j]) continue;
      graph.add_edge(Node(A[i], A[j]), Node(B[i], B[j]));
      graph.add_edge(Node(A[i], B[j]), Node(B[i], A[j]));
    }
  }

  BFS(Node(X, Y), graph);

  int ans = INF;
  for (int i = 0; i < N; i++) {
    ans = min(ans, 2 * graph.get_dist(Node(i, i)));
  }
  for (int i = 0; i < M; i++) {
    ans = min(ans, 2 * graph.get_dist(Node(A[i], B[i])) + 1);
    ans = min(ans, 2 * graph.get_dist(Node(B[i], A[i])) + 1);
  }

  cout << "Case #" << t << ": " << (ans == INF ? -1 : ans) << "\n";
}


int main() {
  int T;
  cin >> T;

  for (int t = 1; t <= T; t++) solve(t);

  return 0;
}

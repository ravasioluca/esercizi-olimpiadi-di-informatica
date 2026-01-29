#include <math.h>
#include <climits>
#pragma GCC optimize("O3, unroll-loops")
using namespace std;

#define f first
#define s second

typedef pair<int, int> ii;

// Macro per il calcolo della distanza tra i e j
#define DIST(i, j, X, Y) ((X[i] == X[j] || Y[i] == Y[j]) ? \
  ((abs(X[i] - X[j]) + abs(Y[i] - Y[j])) / 2) : \
  ((abs(X[i] - X[j]) + abs(Y[i] - Y[j]) - 1) / 2))

#define MAX_M 12000
static int d[MAX_M];
static bool visited[MAX_M];

int alzati(int N, int M, int X[], int Y[]) {
  static int distanza, nodo;
  int ans = INT_MAX;

  for (int i = 0; i < M; i++) {
    d[i] = min(N - 1 - X[i], Y[i]);
  }

  while (true) {
    distanza = INT_MAX;
    for (int i = 0; i < M; i++) {
      if (visited[i]) continue;
      else if(d[i] < distanza){
        distanza = d[i];
        nodo = i;
      }
    }
    if (distanza == INT_MAX) break;
    visited[nodo] = true;

    for (int i = 0; i < M; i++) {
      if (i == nodo) continue;
      else d[i] = min(d[i], max(distanza, DIST(nodo, i, X, Y)));
    }
  }

  for (int i = 0; i < M; i++) {
    ans = min(ans, max(d[i], min(X[i], N - 1 - Y[i])));
  }

  return ans - 1;
}


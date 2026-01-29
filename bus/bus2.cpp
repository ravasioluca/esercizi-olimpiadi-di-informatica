#include <stdlib.h>

#define MAXN 100000
#define MAXL 100000
#define MAXF 300000

typedef struct {
  int line;
  int pos;
} Edge;

int pianifica(int N, int L, int F[MAXL][MAXF], int sizes[MAXL]) {
  Edge* fermate[MAXN];   // Lista di Edge per ogni fermata
  int fermate_size[MAXN] = {0};

  // Allocazione e costruzione lista adiacenza
  for (int i = 0; i < N; ++i) {
    fermate[i] = malloc(16 * sizeof(Edge)); // ipotizzando massimo 16 linee per fermata
  }

  for (int i = 0; i < L; ++i) {
    for (int j = 0; j < sizes[i]; ++j) {
      int f = F[i][j];
      fermate[f][fermate_size[f]].line = i;
      fermate[f][fermate_size[f]].pos = j;
      fermate_size[f]++;
    }
  }

  int visited[MAXN] = {0};
  int line_limit[MAXL];
  for (int i = 0; i < L; ++i) line_limit[i] = MAXF;

  int* queue = malloc(N * sizeof(int));
  int front = 0, rear = 0;
  queue[rear++] = 0;
  visited[0] = 1;

  int time = 0;

  while (front < rear) {
    int sz = rear - front;

    for (int i = 0; i < sz; ++i) {
      int curr = queue[front++];

      if (curr == N - 1) return time;

      for (int j = 0; j < fermate_size[curr]; ++j) {
        int line = fermate[curr][j].line;
        int pos = fermate[curr][j].pos;

        if (line_limit[line] < pos) continue;

        int limit = line_limit[line] < sizes[line] ? line_limit[line] : sizes[line];
        line_limit[line] = pos;

        for (int k = pos + 1; k < limit; ++k) {
          int next = F[line][k];
          if (!visited[next]) {
            visited[next] = 1;
            if (next == N - 1) return time;
            queue[rear++] = next;
          }
        }
      }
    }

    time++;
  }

  time = -1;
}


#include <stdlib.h>

#define ll long long
#define MIN(a,b) (((a)<(b))?(a):(b))
#define MAX(a,b) (((a)>(b))?(a):(b))

typedef struct {
  int f;
  int s;
} Pair;

typedef struct {
  int first;
  ll second;
} PairLL;

// Comparator per qsort su Pair, ordina per .f crescente
static int cmp_pair(const void *a, const void *b) {
  const Pair *pa = a;
  const Pair *pb = b;
  return (pa->f > pb->f) - (pa->f < pb->f);
}

// Funzione principale tradotta
void brucia(int N, int *M, int *B, ll *T) {
  // 1) Alloca e costruisci M_sorted e M_relative
  Pair *M_sorted = malloc(N * sizeof(Pair));
  int *M_relative = malloc(N * sizeof(int));
  for(int i = 0; i < N; i++) {
    M_sorted[i].f = M[i];
    M_sorted[i].s = i;
  }
  qsort(M_sorted, N, sizeof(Pair), cmp_pair);
  for(int i = 0; i < N; i++) {
    M_relative[M_sorted[i].s] = i;
  }

  // 2) Inizializza T con -1
  for(int i = 0; i < N; i++) {
    T[i] = -1;
  }

  // 3) Variabili per i fronti del fuoco
  int l = -1, r = -1;
  int limit_L = -1, limit_R = -1;
  ll time_L = -1, time_R = -1;

  // 4) Code circolari per expand_L e expand_R
  PairLL *expand_L = malloc(N * sizeof(PairLL));
  PairLL *expand_R = malloc(N * sizeof(PairLL));
  int head_L = 0, tail_L = 0;
  int head_R = 0, tail_R = 0;

  // 5) Trova micce iniziali (stessa posizione di 0)
  int *micce = malloc(N * sizeof(int));
  int cnt_micce = 0;
  micce[cnt_micce++] = 0;

  int curr = 0;
  // a destra
  while (M_relative[curr] + 1 < N
    && M_sorted[M_relative[curr]].f
    == M_sorted[M_relative[curr] + 1].f)
  {
    curr = M_sorted[M_relative[curr] + 1].s;
    micce[cnt_micce++] = curr;
  }
  // a sinistra
  curr = 0;
  while (M_relative[curr] - 1 >= 0
    && M_sorted[M_relative[curr]].f
    == M_sorted[M_relative[curr] - 1].f)
  {
    curr = M_sorted[M_relative[curr] - 1].s;
    micce[cnt_micce++] = curr;
  }

  // 6) Inizializza fronti e T per micce iniziali
  for(int i = 0; i < cnt_micce; i++) {
    int m = micce[i];
    T[m] = 0;
    if (B[m] < M[m]) {
      if (l == -1) {
        l = M_relative[m];
        limit_L = B[m];
        time_L = 0;
      } else {
        l = MAX(l, M_relative[m]);
        limit_L = MIN(limit_L, B[m]);
      }
    } else {
      if (r == -1) {
        r = M_relative[m];
        limit_R = B[m];
        time_R = 0;
      } else {
        r = MIN(r, M_relative[m]);
        limit_R = MAX(limit_R, B[m]);
      }
    }
  }

  // 7) Ciclo principale
  int flag = 1;
  while (flag) {
    flag = 0;

    // Precalcola posizioni correnti
    int M_left  = (l >= 0 ? M_sorted[l].f   : 0);
    int M_right = (r >= 0 ? M_sorted[r].f   : 0);

    // Fronte sinistro
    if (l > 0 && M_sorted[l-1].f >= limit_L) {
      flag = 1;
      time_L += M_left - M_sorted[l-1].f;
      l--;
      int id = M_sorted[l].s;
      if (T[id] == -1) {
        T[id] = time_L;
        if (B[id] < M[id]) {
          limit_L = MIN(limit_L, B[id]);
        } else {
          if (r == -1) {
            r = l; limit_R = B[id]; time_R = time_L;
          } else if (limit_R < B[id]) {
            expand_R[tail_R++] = (PairLL){ .first = id, .second = time_L };
          }
        }
      }
    }
    // Expand_L
    else if (head_L < tail_L && l > 0) {
      flag = 1;
      PairLL currLL;
      while (l > 0
        && M_sorted[l-1].f < limit_L
        && head_L < tail_L)
      {
        currLL = expand_L[head_L++];
        limit_L = B[currLL.first];
      }
      time_L = currLL.second + (ll)M[currLL.first] - M_left;
    }

    // Fronte destro
    if (r+1 < N && r != -1 && M_sorted[r+1].f <= limit_R) {
      flag = 1;
      time_R += M_sorted[r+1].f - M_right;
      r++;
      int id = M_sorted[r].s;
      if (T[id] == -1) {
        T[id] = time_R;
        if (B[id] > M[id]) {
          limit_R = MAX(limit_R, B[id]);
        } else {
          if (l == -1) {
            l = r; limit_L = B[id]; time_L = time_R;
          } else if (limit_L > B[id]) {
            expand_L[tail_L++] = (PairLL){ .first = id, .second = time_R };
          }
        }
      }
    }
    // Expand_R
    else if (r+1 < N && r != -1 && head_R < tail_R) {
      flag = 1;
      PairLL currLL;
      while (r+1 < N
        && M_sorted[r+1].f > limit_R
        && head_R < tail_R)
      {
        currLL = expand_R[head_R++];
        limit_R = B[currLL.first];
      }
      time_R = currLL.second + M_right - (ll)M[currLL.first];
    }
  }

}


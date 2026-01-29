#include<bits/stdc++.h>
#define oo INT_MAX
#define f first
#define s second
using namespace std;

int T, H, W;

struct cas {
  int pericolo;
  //   r    c
  pair<int, int> coor;

  bool operator<(cas other) const {
    return pericolo > other.pericolo;
  }

  cas(int pericolo, pair<int, int> coor): pericolo(pericolo), coor(coor) {}
  cas() {}
};

vector<pair<int, int>> nearby(pair<int, int> coor) {
  vector<pair<int, int>> result;
  result.reserve(4);
  for (int i : {-1, 1}) {
    if (coor.f + i < 0 or coor.f + i >= H) continue;
    result.push_back({coor.f + i, coor.s});
  }

  for (int j : {-1, 1}) {
    if (coor.s + j < 0 or coor.s + j >= W) continue;
    result.push_back({coor.f, coor.s + j});
  }

  return result;
}

int test(vector<vector<int>> const &V) {
  int pm = 0;

  vector<vector<int>> esp(H, vector<int>(W, -1));

  priority_queue<cas> PQ;
  PQ.push(cas(0, {0, 0}));

  cas curr;
  while (true) {
    curr = PQ.top();
    PQ.pop();

    if (esp[curr.coor.f][curr.coor.s] != -1) continue;
    if (curr.pericolo > pm) pm = curr.pericolo;

    if (curr.coor.f == H - 1 and curr.coor.s == W - 1) return pm;
    esp[curr.coor.f][curr.coor.s] = curr.pericolo;
    // cerr << "Queue " << curr.pericolo << " {" << curr.coor.f << ", " << curr.coor.s << "}" << endl;

    for (pair<int, int> nc : nearby(curr.coor)) {
      if (esp[nc.f][nc.s] != -1) continue;
      int pericolo = abs(V[curr.coor.f][curr.coor.s] - V[nc.f][nc.s]);
      // cerr << curr.coor.f << ", " << curr.coor.s << " -> " << nc.f << ", " << nc.s << " " << pericolo << endl;
      PQ.push(cas(pericolo, nc));
    }
  }
}

int main() {
  cin >> T;

  for (int i = 0; i < T; i++) {
    cin >> H >> W;
    vector<vector<int>> V(H, vector<int>(W));

    for (vector<int> &riga : V) {
      for (int &x : riga) {
        cin >> x;
      }
    }

    cout << "Case #" << i + 1 << ": " << test(V) << endl;
  }
}

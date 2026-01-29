#include <bits/stdc++.h>
using namespace std;

int pianifica(int N, int L, vector<vector<int>> F) {
    vector<vector<pair<int, int>>> adj(N); // fermata -> lista di (linea, posizione)
    for (int i = 0; i < L; ++i) {
        for (int j = 0; j < (int)F[i].size(); ++j) {
            adj[F[i][j]].emplace_back(i, j);
        }
    }

    queue<tuple<int, int, int>> q; // (linea, posizione, cambi)
    vector<vector<bool>> visited(L); // visited[linea][posizione]
    for (int i = 0; i < L; ++i) visited[i].resize(F[i].size(), false);

    vector<bool> fermata_usata(N, false);

    // Inizia da tutte le linee che passano da 0
    for (auto [linea, pos] : adj[0]) {
        q.emplace(linea, pos, 0);
        visited[linea][pos] = true;
    }
    fermata_usata[0] = true;

    while (!q.empty()) {
        auto [linea, pos, cambi] = q.front(); q.pop();

        // Avanza lungo la linea
        for (int i = pos + 1; i < (int)F[linea].size(); ++i) {
            if (visited[linea][i]) break;
            visited[linea][i] = true;

            int fermata = F[linea][i];
            if (fermata == N - 1) return cambi;

            // Cambio linea da questa fermata
            if (!fermata_usata[fermata]) {
                fermata_usata[fermata] = true;
                for (auto [nuova_linea, nuova_pos] : adj[fermata]) {
                    if (!visited[nuova_linea][nuova_pos]) {
                        visited[nuova_linea][nuova_pos] = true;
                        q.emplace(nuova_linea, nuova_pos, cambi + 1);
                    }
                }
            }
        }
    }

    return -1;
}


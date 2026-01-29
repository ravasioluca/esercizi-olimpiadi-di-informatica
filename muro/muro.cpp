#include <iostream>
#include <string>
#include <vector>

using namespace std;

void solve(int t) {
    int N, Q;
    cin >> N >> Q;

    vector<int> L(Q);
    for (int i = 0; i < Q; i++) {
        cin >> L[i];
    }

    int colori = 0;

    for(auto c: L){
        colori = min(N-c+1, colori + 1);
    }

    cout << "Case #" << t << ": " << colori << endl;
}

int main() {
    // se preferisci leggere e scrivere da file
    // ti basta decommentare le seguenti due righe:

    int T;
    cin >> T;

    for (int t = 1; t <= T; t++) {
        solve(t);
    }

    return 0;
}

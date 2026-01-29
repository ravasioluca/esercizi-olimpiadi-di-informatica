#include <bits/stdc++.h>
using namespace std;

int solve(int t) {
    int N;
    cin >> N;

    vector<pair<int, int>> cities(N);
    for(int i = 0; i < N; ++i) {
        cin >> cities[i].first >> cities[i].second;
    }

    int index = 1;
    set<pair<int, int>> current = {cities[0]};

    while(true){
        current.insert(cities[index]);

        int last = 0;
        for(auto c: current){
            if(c.second < last){
                return index;
            }else{
                last = c.second;
            }
        }

        index++;

        if(index == N){
            return N;
        }

    }

    int risposta = 42;

    // aggiungi codice..

    
}

int main() {
    // se preferisci leggere e scrivere da file
    // ti basta decommentare le seguenti due righe:

    int T;
    cin >> T;

    for (int t = 1; t <= T; t++) {
        cout << "Case #" << t << ": " << solve(t) << "\n";;
    }

    return 0;
}

#include <bits/stdc++.h>

using namespace std;

const int oo = numeric_limits<int>::max();


void solve(int t) {
    int N;
    cin >> N;

    vector<int> W(N);
    for (int i = 0; i < N; i++) {
        cin >> W[i];
    }

    W.push_back(-1);


    int minimum = 0;
    int maximum = oo;
    int current = 0;
    int last = 0;

    bool newline = false;
    for(auto i: W){
        current += i + 1;

        if(newline){
            maximum = min(maximum, last + i -1);
            newline = false;
        }

        if(i == -1){
            minimum = max(current-1, minimum);
            last = current;
            current = 0;
            newline = true;
        }
    }

    

    cout << "Case #" << t << ": " << minimum << " " << maximum << "\n";
}

int main() {
    // se preferisci leggere e scrivere da file
    // ti basta decommentare le seguenti due righe:

    freopen("newlines_input_1.txt", "r", stdin);
    freopen("output.txt", "w", stdout);

    int T;
    cin >> T;

    for (int t = 1; t <= T; t++) {
        solve(t);
    }

    return 0;
}

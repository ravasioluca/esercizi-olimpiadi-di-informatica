#include <bits/stdc++.h>

using namespace std;

void solve(int t) {
    int x1, y1, x2, y2, x3, y3;
    cin >> x1 >> y1;
    cin >> x2 >> y2;
    cin >> x3 >> y3;

    multiset<int> setx = {x1, x2, x3};
    multiset<int> sety = {y1, y2, y3};
    
    int xf, yf = -1;

    for(int x: {x1, x2, x3}){
        if(setx.count(x) == 1){
            xf = x;
            continue;
        }
    }

    for(int y: {y1, y2, y3}){
        if(sety.count(y) == 1){
            yf = y;
            continue;
        }
    }


    cout << "Case #" << t << ": " << xf << " " << yf << "\n";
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

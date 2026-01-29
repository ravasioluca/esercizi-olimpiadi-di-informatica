#include<bits/stdc++.h>

using namespace std;

void solve(int t) {
    int N, M, Q;
    cin >> N >> M >> Q;

    string S;
    cin >> S;

    vector<vector<char>> cestini(M);

    string risposta;

    for(char c: risposta){//S
        cestini[0].push_back(c);
    };

    for (int i = 0; i < Q; i++) {
        char type;
        int a, b;
        cin >> type >> a >> b;

        if (type == 's') {
            char element = cestini[a].back();
            cestini[b].push_back(element);
            cestini[a].pop_back();
            //cout << "move" << a << b << endl;
        } else {
            
            char anws = cestini[a][b];
            //cout << "check" << a << b << anws << "-" << endl;
            risposta.push_back(anws);
        }
    }

    cout << "Case #" << t << ": " << risposta << endl;
}

int main() {
    int T;
    cin >> T;

    for (int t = 1; t <= T; t++) {
        solve(t);
    }

    return 0;
}

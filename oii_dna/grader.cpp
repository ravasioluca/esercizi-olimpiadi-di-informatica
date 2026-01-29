#include <cstring>
#include <iostream>
#include <string>

using namespace std;

#include"dna.cpp"

static string secret;
static size_t cnt;

bool test(string qry) {
    cnt += 1;
    return secret.find(qry) != string::npos;
}

int main() {
    cin.exceptions(ios::failbit | ios::badbit);

    // se preferisci leggere e scrivere da file ti basta decommentare le seguenti due righe:
    // freopen("input.txt", "r", stdin);
    // freopen("output.txt", "w", stdout);

    cin >> secret;

    cnt = 0;
    auto ans = analizza(secret.size());

    if (ans == secret) {
        cout << "Risposta corretta!\n" << cnt << " chiamate a test." << endl;
    } else {
        cout << ans << endl;
        cout << secret << endl;
        cout << "Risposta sbagliata!" << endl;
    }

    return 0;
}

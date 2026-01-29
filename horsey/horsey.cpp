#include <bits/stdc++.h>
using namespace std;

int main() {

    int T;
    cin >> T;
    for (int test = 1; test <= T; ++test) {
        long long unsigned N, M, H, W;
        cin >> N >> M >> H >> W;
        


        if(gcd(H, W) != 1){
          cout << "NO" << endl;
        }else if(((H+W) % 2) == 0){
          cout << "NO" << endl;
        }else{
          long long unsigned m_N = max(H, W) * 2LLU;
          long long unsigned m_M = H + W;

          if(m_N <= N and m_M <= M){
            cout << "YES" << endl;
          }else if(m_N <= M and m_M <= N){
            cout << "YES" << endl;
          }else{
            cout << "NO" << endl;
          }
        }

    }

    return 0LL;
}

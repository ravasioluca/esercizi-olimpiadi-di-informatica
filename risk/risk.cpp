#include <bits/stdc++.h>
using namespace std;

int main() {
  int T;
  cin >> T;
  for(int t=0; t<T; t++){
    int N,M;
    cin >> N >> M;
    if(N<M){
      cout << "filippo" << endl;
      continue;
    }
    if(N==M){
      if(N==3) cout << "draw" << endl;
      else cout << "filippo" << endl;
      continue;
    }
    int y= N/3, x = N/3;
    if(N%3==2) y++;
    if(M<=x){
      cout << "tommaso" << endl;
      continue;
    }else if(M-x-1==y){
      cout << "draw" << endl;
      continue;
    }else if(M-x-1>y){
      cout << "filippo" << endl;
      continue;
    }
    cout << "tommaso" << endl;
  }
}

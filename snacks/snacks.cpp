#include <bits/stdc++.h>

using namespace std;

int main() {
  // uncomment the following lines if you want to read/write from files
  // ifstream cin("input.txt");
  // ofstream cout("output.txt");

  int N, X, a;
  cin >> N >> X;

  priority_queue<int, vector<int>, greater<int>> L;
  for (int i = 0; i < N; i++) {
    cin >> a;
    L.push(a);
  }

  int turns = 0;

  while(L.size() >= 2){
    int a = L.top(); L.pop();
    int b = L.top(); L.pop();

    if(a+b <= X){
      turns += 1;
      // cerr << "turn " << a << " " << b << endl;
    }else{
      // cerr << "turnss " << a << " " << b << endl;
      // cerr << "turns " << 2 + L.size() << endl;
      turns += 2 + L.size();
      cout << turns << endl; // print the result
      return 0;
    }
  }

  cout << turns + L.size() << endl; // print the result
  return 0;
}

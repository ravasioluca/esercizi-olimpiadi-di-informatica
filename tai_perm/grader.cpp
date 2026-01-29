#include <bits/stdc++.h>

using namespace std;

int trova(int N);

int main(){
  int N = 0;
  cin >> N;
  assert(N >= 1 && N <= 1e6);
  int ret = trova(N);
  cout << ret << '\n';
  return 0;
}

#include"connessioni.cpp"

int main() {
  int N, Q;
  cin >> N >> Q;

  inizia(N);

  for (int i = 0; i < Q; i++) {
    int X, Y; 
    cin >> X >> Y;
    cout << collega(X, Y) << "\n";
  }
}

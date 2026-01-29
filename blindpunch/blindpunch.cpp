#include <bits/stdc++.h>

using namespace std;

int T, N, K, i, j;
long double prob;

struct blatta{
  long double p_alive = 1.0;
  long double p_survive;
  long double delta_next;

  blatta(){}

  blatta(long double p_die){
    p_survive = 1.0 - p_die;
    delta_next = p_die;
  }

  void punch(){
    p_alive *= p_survive;
    delta_next = p_alive * (1 - p_survive);
  }

  bool operator<(const blatta &other) const{
    return delta_next < other.delta_next;
  }

};

int main() {
  cin >> T;
  for(i=0; i<T; i++) {
    cin >> N >> K;
    priority_queue<blatta> S = {};
    for(j=0; j<N; j++){
      assert(1 == scanf("%Lf", &prob));
      S.push(blatta(prob));
    }
    long double result = N;

    blatta curr;
    for(int c=0; c<K; c++){
      curr = S.top(); S.pop();
      curr.punch();
      S.push(curr);
    }

    for(int c=0; c<N; c++){
      curr = S.top(); S.pop();

      result -= curr.p_alive;
    }

    result = floor(result * 1000000) / 1000000;
    printf("%.6Lf\n", result);

  }

  return 0;
}

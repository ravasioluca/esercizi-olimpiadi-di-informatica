#include <bits/stdc++.h>

using namespace std;

template <typename T>
ostream& operator<<(ostream& o, const vector<T>& v){
    o << "[ ";
    for(auto i: v){
        o << i << " ";
    }
    o << "]";
    return o;
};

vector<int> prime_numbers = {};

bool is_prime(int n){
  if(not prime_numbers.empty()){
    if(prime_numbers.back() == n) return true;
    if(n < prime_numbers.back()){
      return binary_search(prime_numbers.begin(), prime_numbers.end(), n);
    }
  }
  for(int prime: prime_numbers){
    if(n%prime == 0){
      return false;
    }
  }
  prime_numbers.push_back(n);
  return true;
}

int solve(){
  int N;
  cin >> N;
  vector<int> V(N);
  int M = 0;
  for(int &x: V){
    cin >> x;
    if(M<x) M = x;
  }

  int risposta = 1;
  int i = 2;

  while(i<M){
    if(is_prime(i)){
      bool found = false;
      for(int c=0; c<N; c++){
        if(V[c]%i == 0){
          V[c] /= i;
          found = true;
        }
      }
      if(found){
        risposta *= i;
      }else{
        i++;
      }
    }else{
      i++;
    }
  }

  return risposta;
}

int main(){
    int T;
    cin >> T;
    for (int i = 0; i < T; i++){
        cout << "Case #" << i+1 << ": " << solve() << endl;
  }
    return 0;
}

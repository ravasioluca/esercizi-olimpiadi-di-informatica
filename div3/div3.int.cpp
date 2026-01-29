#include<bits/stdc++.h>
#define ll long long
#define pb push_back
using namespace std;

ll toInt(vector<ll> V, int except_occ, int except = -1){
  ll num = 0;
  int i = 0;
  for(int d: V){
    if(d != -1){
      num += d*(pow(10, V.size() - except_occ - 1 - i));
      i++;
    }
  }
  return num;
}

ll solve(string input){
  vector<ll> V;
  set<char> moduli;
  for(char c: input){
    c -= '0';
    moduli.insert(c % 3);
    V.pb(c);
  }
  int modulo_sum = 0;
  for(int i: V){
    modulo_sum += i % 3;
  }
  
  modulo_sum %= 3;
  if(modulo_sum == 0){
    return toInt(V, 0);
  }else{
    int rmd = modulo_sum;
    if(moduli.count(rmd)){
      // prova a rimuovere una sola cifra
      ll last = -1;
      for(int i = 0; i<V.size(); i++){
        if((V[i] % 3) == rmd){
          if(V[i] < V[i+1]){
            V[i] = -1;
            return toInt(V, 1);
          }
          last = i;
        }
      }
      V[last] = -1;
      return toInt(V, 1);
    }else{
      // prova a rimuovere due cifre
      rmd = 3 - rmd;
      if(moduli.count(rmd) >= 2){
        vector<ll> rec;
        short lts = 2;

        for(int i = 0; i<V.size(); i++){
          if ((V[i]) % 3 == rmd){
            if(V[i] < V[i+1]){
              V[i] = -1;
              lts--;
              if(lts == 0){return toInt(V, 2);}
              rec.pb(i);
            }
          }
        }
        while(lts > 0){
          V[V.size()-lts] = -1;
          lts--;
        }
        return toInt(V, 2);
      }
      else{
        return -1;
      }
    }
  }
}

int main(){
  int N;
  cin >> N;
  string input;
  for(int _ = 0; _ < N; _++){
    cin >> input;
    ll s = solve(input);

    cout << s << endl;
  }
}

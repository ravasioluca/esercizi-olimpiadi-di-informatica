#include<bits/stdc++.h>
#define ll long long
#define pb push_back
using namespace std;

ll toInt(vector<int> V, int except_occ, int except = -1){
  ll num = 0;
  int i = 0;
  for(int d: V){
    if(d != -1) num += d*(pow(10, V.size() - except_occ - 1));
  }

  if (num) return num;
  else return -1;
}

int solve(string input){
  vector<int> V;
  set<short> moduli;
  for(char c: input){
    c -= '0';
    moduli.insert(c % 3);
    V.pb(c);
  }
  int modulo_sum = toInt(V, 0) % 3;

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
      assert(last != -1);
      V[last] = -1;
      return toInt(V, 1);
    }else{
      // prova a rimuovere due cifre
      rmd = 3 - rmd;
      if(moduli.count(rmd) >= 2){
        int last1, last2 = -1;
        int rec;
        short lts = 2;

        for(int i = 0; i<V.size(); i++){
          if ((V[i] % 3) == rmd){
            if(V[i] < V[i+1]){
              assert(lts == 1 | lts == 2);
              if(lts == 2){
                rec = i;
                lts --;
              }
              else{
                  V[rec] = -1; V[i] = -1;
                  return toInt(V, 2);
              }
            }
            last1 = last2;
            last2 = i;
          }
        }
        assert(last1 != -1);
        assert(last2 != -1);

        V[last1] = -1;
        V[last2] = -1;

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
    cout << solve(input) << endl;
  }
}

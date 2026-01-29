#include<bits/stdc++.h>
#define ll long long
#define pb push_back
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

string toStr(vector<int> V, int except = -1){
  string s;
  char c;
  for(int i: V){
    c = i + '0';
    if(c == -1 + '0'){
      continue;
    }
    s += c;
  }
  return s;
}

string solve(string input){
  vector<int> V;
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
    return toStr(V);
  }else{
    int rmd = modulo_sum;
    if(moduli.count(rmd)){
      // prova a rimuovere una sola cifra
      ll last = -1;
      for(int i = 0; i<V.size(); i++){
        if((V[i] % 3) == rmd){
          if(i+1 < V.size()){
            if(V[i] < V[i+1]){
              V[i] = -1;
              return toStr(V);
            }
          }
          last = i;
        }
      }
      V[last] = -1;
      return toStr(V);
    }else{
      // prova a rimuovere due cifre
      rmd = 3 - rmd;
      if(moduli.count(rmd) >= 2){
        int last1, last2 = -1;
        int rec;
        short lts = 2;

        for(int i = 0; i<V.size(); i++){
          if ((V[i] % 3) == rmd){
            if(i+1 < V.size()){
              if(V[i] < V[i+1]){
                assert(lts == 1 | lts == 2);
                if(lts == 2){
                  rec = i;
                  lts --;
                }
                else{
                    V[rec] = -1; V[i] = -1;
                    return toStr(V);
                }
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

        return toStr(V);
      }
      else{
        return "-1";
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
    string s = solve(input);
    
    bool foundNonZero = false;
    for(char c: s){
        if(foundNonZero) cout << c;
        else{
            if(c != '0'){
                foundNonZero = true;
                cout << c;
            }
        }
    }
    if(! foundNonZero) cout << "-1";
    cout << "\n";
  }
}

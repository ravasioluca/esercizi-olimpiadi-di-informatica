#include<bits/stdc++.h>
#define ll long long
#define pb push_back
using namespace std;

string fix_string(vector<short> V, int except = -1){
  V.erase(remove(V.begin(), V.end(), except), V.end());

  int i = 0;
  while ((V[i] == 0) & (i < V.size())) i++;
  V.erase(V.begin(), V.begin() + i);

  if(!V.empty()){
    string s;
    for(auto c: V) s += '0' + c;
    return s;
  }else{
    return "-1";
  }
}

string max_string(string a, string b){
  if(a=="-1") return b;
  if(b=="-1") return a;

  if(a.size() > b.size()){
    return a;
  }else if(a.size() < b.size()){
    return b;
  }else{
    return max(a, b);
  }
}

// prova a rimuovere una sola cifra
vector<short> remove_1d(int rmd, vector<short> V){
  long long last = -1;
  for(long long i = 0; i<V.size(); i++){
    if((V[i] % 3) == rmd){
      if(i+1 < V.size()){
        if(V[i] < V[i+1]){
          V[i] = -1;
          return V;
        }
      }
      last = i;
    }
  }
  assert(last != -1);
  V[last] = -1;
  return V;
}

string solve(string input){
  vector<short> V;
  V.reserve(input.size());
  long long unsigned moduli[3] = {0};

  for(char c: input){
    c -= '0';
    moduli[c%3] += 1;
    V.pb(c);
  }

  long long unsigned mod = 0;
  for(long long unsigned i: V){
    mod += i % 3;
  }
  mod %= 3;

  if(mod == 0){
    return fix_string(V);
  }else{
    vector<string> poss_sol = {};

    int rmd = mod;
    if(moduli[rmd]){
      poss_sol.pb(fix_string(remove_1d(rmd, V)));
    }

    rmd = 3 - rmd;
    if(moduli[rmd] >= 2){
      poss_sol.pb(fix_string(remove_1d(rmd, remove_1d(rmd, V))));
    }

    switch(poss_sol.size()){
      case 1: return poss_sol[0];
      case 2: return max_string(poss_sol[0], poss_sol[1]);
      default: return "-1";
    }
  }
}

int main(){
  freopen("output.txt","w",stdout);
  freopen("input.txt","r",stdin);

  long long unsigned N;
  cin >> N;
  string input;
  for(int _ = 0; _ < N; _++){
    cin >> input;
    cout << solve(input) << endl;
  }
}

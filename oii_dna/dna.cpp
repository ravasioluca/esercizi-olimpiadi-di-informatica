#include <bits/stdc++.h>

using namespace std;

unordered_set<string> checked;

bool test(string T);

bool poss(string const &s){
  string ss = s;
  for(int i=0; i<s.size(); i++){
    ss = s.substr(i);
    if(0 < checked.count(ss)){
      return false;
    }
  }

  return test(s);
}

string analizza(int N) {
  if(not test("0")) return string(N, '1');
  if(not test("1")) return string(N, '0');

  string S = "1";
  N--;

  checked.clear();

  // int bit = 10;
  // for(int n=2; n<bit; n++){
  //   for(int i=0; i<(1<<bit); i++){
  //     bitset<32> seq(i);
  //     string curr = seq.to_string().substr(32 - n);
  //     if(checked.count(curr)==0){
  //       if(! poss(curr)){
  //         checked.insert(curr);
  //       }
  //     }
  //   }
  // }

  int l0 = 0;

  while(N>0){
    if(l0*l0 >= N){
      if(!poss(S)){
        N += l0;
        S.erase(S.size() - l0);
        for(int i=l0/2; i>=1; i/=2){
          if(poss(S+string(i, '0'))){
            N -= i;
            S += string(i, '0');
          }
        }
        break;
      }
      l0 = 0;
    }
    if(poss(S+"1")){
      S+="1";
      N--; l0 = 0;
    }else if(poss(S+"0")){
      checked.insert(S+"1");
      S+="0";
      N--; l0++;
    }else{
      checked.insert(S + "1");
      checked.insert(S + "0");
      break;
    }
  }

  while(N>0){
    if(poss("1" + S)){
      S = "1" + S;
      N--;
    }else{
      checked.insert("1" + S);
      S = "0" + S;
      N--;
    } 
  }
  return S;
}

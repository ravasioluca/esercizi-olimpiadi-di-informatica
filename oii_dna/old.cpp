#include <bits/stdc++.h>

using namespace std;

bool test(string T);

string analizza(int N) {
  if(not test("0")) return string(N, '1');
  if(not test("1")) return string(N, '0');

  string S = "1";
  N--;

  unordered_set<string> checked;
  int l0 = 0;

  while(N>0){
    if(l0*l0 >= N){
      if(!test(S)){
        N += l0;
        S.erase(S.size() - l0);
        for(int i=l0/2; i>=1; i/=2){
          if(test(S+string(i, '0'))){
            N -= i;
            S += string(i, '0');
          }
        }
        break;
      }
      l0 = 0;
    }
    if(0 == checked.count(S+"1") and test(S+"1")){
      S+="1";
      N--; l0 = 0;
    }else if(0 == checked.count(S+"0")){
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
    if(0 == checked.count("1" + S) and test("1" + S)){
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

#include<bits/stdc++.h>
using namespace std;

#define ll long long

#define f first
#define s second

#define d(x) cerr << __LINE__ << ": " << #x << " = " << x << endl
const ll oo = numeric_limits<ll>::max();

typedef vector<int> vi;
typedef pair<bool, char> ii;
void aggiungi();
void copia();
void incolla();

#define AG 0
#define CPIN 1
#define IN 1
#define CP 2

ll val[9] = {2, 3, 4, 5, 7, 11, 13, 17, 19};

unordered_map<ll, pair<ll, list<ii>>> MEM;

pair<ll, list<ii>> DP(ll x){
  if(x <= 5){
    pair<ll, list<ii>> result = {0, {}};
    result.f = x;
    result.s.emplace_back(AG, x); 
    return result;
  }

  if(MEM.count(x) != 0) return MEM[x];

  pair<ll, list<ii>> m = {oo, {}};
  pair<ll, list<ii>> r;
  for(int i=0; i<9; i++){
    r = DP(x / val[i]);
    r.f += + val[i] + 1 + (x % val[i]);
    r.s.push_back({CPIN, val[i]});
    if((x % val[i])) r.s.push_back({AG, x % val[i]});

    m = min(m, r);
  }

  return MEM[x] = m;
}

pair<ll, list<ii>> DP2(ll x){
  if(x <= 4){
    pair<ll, list<ii>> result = {0, {}};
    result.f = x;
    result.s.emplace_back(AG, x); 
    return result;
  }

  pair<ll, list<ii>> r;
  if(x % 4 == 0){
    r = DP(x / 4);
    r.f += 5;
    r.s.push_back({CPIN, 4});

    return r;
  }else{
    r = DP(x / 2);
    r.f += 3;
    r.s.push_back({CPIN, 2});

    return r;
  }
}


void auguri(long long int N) {
  pair<ll, list<ii>> result;
  if((N & (N - 1)) == 0){
    stack<short> S;

    while(N > 6){
      if(N%4 == 0){
        S.push(IN);
        S.push(IN);
        S.push(IN);
        S.push(CP);
        N /= 4;
      }else if(N%3 == 0){
        S.push(IN);
        S.push(IN);
        S.push(CP);
        N /= 3;
      }else if(N%2 == 0){
        S.push(IN);
        S.push(CP);
        N /= 2;
      }else{
        S.push(AG);
        N -= 1;
      }
    }
    while(N > 0){S.push(AG); N--;}

    while(! S.empty()){
      switch(S.top()){
        case AG:
          aggiungi();
          break;
        case CP:
          copia();
          break;
        case IN:
          incolla();
          break;
      }
      S.pop();
    }
    return;
  }else result = DP(N);

  for(ii OP: result.s){
    if(OP.f == AG){
      for(int i=0; i<OP.s; i++) aggiungi();
    }

    if(OP.f == CPIN){
      copia();
      for(int i=1; i<OP.s; i++) incolla();
    }
  }
}


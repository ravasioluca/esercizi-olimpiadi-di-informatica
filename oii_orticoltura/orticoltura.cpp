#include<bits/stdc++.h>
using namespace std;

#define f first
#define s second

#define ll long long
#define llu long long unsigned
#define oo INT_MAX;

#define pb push_back
#define rb pop_back

#define d(x) cerr << __LINE__ << ": " << #x << " = " << x << endl

typedef pair<long double, long double> ii;
typedef vector<int> vi;
typedef vector<vi> mi;

using namespace std;


void posiziona(int D, int T);

void budget(int B);

// ii -> x, -y
// quanti turni in più deve stare acceso un irrigatore che irriga A per irrigare anche B
long double distanza_ir(ii A, ii B){
  return abs(B.f - A.f) - A.s + B.s;
}


// quanto costa in più irrigare A e B con un unico irrigatore anzichè con 2. (senza considerare il costo degli irrigatori)
long double costo_aggiuntivo_fusione(ii A, ii B){
  return (abs(B.f - A.f) - A.s - B.s)/2;
}

// Ordina i semi nei vettori X e P in base alla posizione x di ciascun seme
void ordina_semi(int N, vector<int>& X, vector<int>& P){
  vector<ii> MEM;
  for(int i=0; i<N; i++){
    MEM.emplace_back(X[i], P[i]);
  }
  sort(MEM.begin(), MEM.end());
  X.clear(); P.clear();
  for(int i=0; i<N; i++){
    X.push_back(MEM[i].f);
    P.push_back(MEM[i].s);
  }
}


void irriga(int C, int N, vector<int>& X, vector<int>& P){
  ordina_semi(N, X, P);
  deque<ii> positions;

  ii curr = {X[0], P[0]};
  for(int i=1; i<N; i++){
    if(distanza_ir(curr, {X[i], P[i]}) <= 0) continue;
    else if (distanza_ir({X[i], P[i]}, curr) <= 0) curr = {X[i], P[i]};
    else{
      positions.push_back(curr);
      curr = {X[i], P[i]};
    }
  }
  positions.push_back(curr);

  while(true){
    int S = positions.size();

    ii curr = positions[0];

    for(int i=1; i<S; i++){
      long double d = costo_aggiuntivo_fusione(curr, positions[i]);
      long double dj = distanza_ir(curr, positions[i]);
      long double dd = costo_aggiuntivo_fusione(positions[i], curr);
      long double ddj = distanza_ir(positions[i], curr);
      if(dj <= 0 or ddj <=0){
        if(dj <= ddj){

        }else{
          curr = positions[i];
        }
      }else if(d <= C and d <= dd){
        curr.f += dj/2;
        curr.s += dj/2;
      }else if(dd <= C){
        curr.f = positions[i].f - ddj/2;
        curr.s = positions[i].s + ddj/2;
      }else{
        positions.push_back(curr);
        curr = positions[i];
      }
    }
    positions.push_back(curr);

    for(int i=0; i<S; i++) positions.pop_front();

    if(S == positions.size()) break;
  }

  int B = C * positions.size();
  for(ii pos: positions){
    B += (ll)(pos.s);
    posiziona(pos.f, pos.s);
  }

  budget(B);

}


#include<bits/stdc++.h>

using namespace std;

struct myComp {
    constexpr bool operator()(
        pair<int, int> const& a,
        pair<int, int> const& b)
        const noexcept
    {
        return a.second > b.second;
    }
};

void dijkstra(vector<int> &CONOSCIUTI, vector<bool> &CONOSCIUTI_CK, priority_queue<pair<int, int>, vector<pair<int, int>>, myComp> &FRONTIERA, vector<vector<pair<int, int>>> &AL, int N){
  auto t = FRONTIERA.top();

  for(auto c: AL[t.first]){
    if(CONOSCIUTI_CK[c.first]){
      CONOSCIUTI[c.second] = min(CONOSCIUTI[c.first], t.second + c.second);
    }else{
      FRONTIERA.push({c.first, t.second + c.second})
    }
    if(c.first == (N-1)){

    }
  }
  

}

int main(){
  int N, M;
  cin >> N >> M;

  //                 node weigth
  vector<vector<pair<int, int>>> AL(N);
  int a, b, w;
  for(int _=0; _<M; _++){
    cin >> a >> b >> w;
    AL[a-1].push_back({b-1, w});
  }

  vector<int> CONOSCIUTI(N);
  vector<bool> CONOSCIUTI_CK(N);
  priority_queue<pair<int, int>, vector<pair<int, int>>, myComp> FRONTIERA;
  FRONTIERA.push({0, 0});
}

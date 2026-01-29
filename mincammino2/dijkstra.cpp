#include<bits/stdc++.h>
using namespace std;
#define f first
#define s second
#define ll long long
#define pb push_back
#define llu long long
const ll oo = numeric_limits<ll>::max();

//HACKS BETTER CODE
typedef pair<ll,ll> ii;
typedef vector<ii> vii;
typedef vector<vii> mii;
#define loop(x) for(int _=0; _<x; _++)

struct myComp {
    constexpr bool operator()(
        pair<ll, ll> const& a,
        pair<ll, ll> const& b)
        const noexcept
    {
        return a.second > b.second;
    }
};

//cout pair<int, int>
ostream& operator<<(ostream& o, const pair<ll, ll>& v){
  o << "(" << v.first << ", " << v.second << ")";
  return o;
};


//cout vector
template <typename T>
ostream& operator<<(ostream& o, const vector<T>& v){
    o << "[ ";
    for(auto i: v){
        o << i << " ";
    }
    o << "]";
    return o;
};

vector<ll> dijkstra(mii const & graph){
  vector<ll> distance(graph.size(),oo);
  priority_queue<ii, vii, myComp> pq;
  pq.push({0, 0});

  ii curr;
  while(not pq.empty()){
    curr = pq.top();
    pq.pop();
    if(curr.second > distance[curr.first]) continue;
    

    for(auto i: graph[curr.first]){
      if(distance[i.first] > (curr.second + i.second)){
        distance[i.first] = (curr.second + i.second);
        pq.push({i.first, distance[i.first]});
      }
    }
  }
  return distance;
}

void mincammino(int N, int M, vector<int> X, vector<int> Y, vector<int> P, vector<long long>& D) {
  mii graph(N);
  int a, b, w;
  for(int _=0; _<M; _++){
    graph[X[_]].push_back({Y[_], P[_]});
  }

  D = dijkstra(graph);
  for(ll &d: D) if(d == oo) d = -1;
}

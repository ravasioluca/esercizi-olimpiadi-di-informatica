#include<bits/stdc++.h>
using namespace std;
#define f first
#define s second
#define ll long long
#define pb push_back
#define llu long long
const int oo = numeric_limits<int>::max();

//HACKS BETTER CODE
typedef pair<int,int> ii;
typedef vector<ii> vii;
typedef vector<vii> mii;
#define loop(x) for(int _=0; _<x; _++)

struct myComp {
    constexpr bool operator()(ii const& a, ii const& b) const noexcept{
        return a.second > b.second;
    }
};

int dijkstra(mii const & graph, int source, int target){
  if(target == source) return 0;
  vector<int> distance(graph.size(),oo);
  priority_queue<ii, vii, myComp> pq;
  pq.push({source, 0});

  ii curr;
  while(not pq.empty()){
    curr = pq.top();
    pq.pop();
    if(curr.second > distance[curr.first]) continue;
    if(curr.first == target) return distance[curr.first];

    for(auto i: graph[curr.first]){
      if(distance[i.first] > (curr.second + i.second)){
        distance[i.first] = (curr.second + i.second);
        pq.push({i.first, distance[i.first]});
      }
    }
  }
  return -1;

}

int main(){
	ifstream in("input.txt");
	ofstream out("output.txt");

  int N, M;
  int S, T;
  in >> N >> M;
  in >> S >> T;

  mii graph(N);
  int a, b, w;
  for(int _=0; _<M; _++){
    in >> a >> b >> w;
    graph[a-1].push_back({b-1, w});
  }

  out << dijkstra(graph, S-1, T-1) << endl;
}

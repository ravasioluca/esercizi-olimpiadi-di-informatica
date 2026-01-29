#include<bits/stdc++.h>
using namespace std;
const int oo = numeric_limits<int>::max();

typedef pair<int,int> ii;
typedef vector<ii> vii;
typedef vector<vii> mii;

struct step{
    int curr, dist;

    step(){}
    step(int c, int d)
    : curr(c), dist(d) {}

    bool operator<(const step& s) //operator< per la coda di priorità
    const { return dist>s.dist; }
};

int v, e;
mii adj;

int dijkstra(mii& graph, int source, int target)
{
    vector<int> distance(graph.size(),oo); //distanze da source
    priority_queue<step> pq; //coda di priorità
    step head;
    pq.push({source,0}); //inserisco il primo step

    while(!pq.empty()){
        head = pq.top(); //prendo lo step alla distanza minore
        pq.pop();

        if(distance[head.curr]==oo){ //se non ho già chiuso questo nodo
            distance[head.curr]=head.dist; //aggiorno la distanza

            if(head.curr==target) return head.dist; //se è il mio target termino

            for(auto x : graph[head.curr]) //per ogni nodo adiacente
                if(distance[x.first]>head.dist+x.second) //se per raggiungerlo migliorerò il risultato
                    pq.push({x.first,head.dist+x.second}); //lo aggiungo alla coda
        }
    }

    return distance[target];
}

int main()
{
	ifstream in("input.txt");
	ofstream out("output.txt");

  in >> v >> e;
  adj.resize(v+1);
  for(int x=0, i, j, w; x<e; ++x){
      in >> i >> j >> w;
      adj[i].push_back({j,w}); // i->j di peso w
      adj[j].push_back({i,w}); // j->i di peso w
  }

  out << dijkstra(adj,1,v) << "\n";

	return 0;
}


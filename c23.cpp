#include <bits/stdc++.h>
using namespace std;

class Planet{
public:
    int id;
    int x, y, z;

    Planet(int id, int x, int y, int z){
        this->id = id;
        this->x = x;
        this->y = y;
        this->z = z;
    }
};

class Edge{
public:
    int u, v, wt;

    Edge(int u, int v, int wt){
        this->u = u;
        this->v = v;
        this->wt = wt;
    }

    bool operator<(const Edge &other) const{
        return wt < other.wt;
    }
};

class Graph{
public:
    int V;
    vector<Edge> edges;
    vector<int> par, Rank;

    Graph(int V){
        this->V = V;

        for(int i=0;i<V;i++){
            par.push_back(i);
            Rank.push_back(0);
        }
    }

    void addEdge(int u,int v,int wt){
        edges.push_back(Edge(u,v,wt));
    }

    int find(int x){
        if(par[x]==x) return x;
        return par[x]=find(par[x]);
    }

    void unionByRank(int a,int b){
        int pa=find(a);
        int pb=find(b);

        if(pa==pb) return;

        if(Rank[pa]<Rank[pb]){
            par[pa]=pb;
        }
        else if(Rank[pa]>Rank[pb]){
            par[pb]=pa;
        }
        else{
            par[pb]=pa;
            Rank[pa]++;
        }
    }

    long long Kruskal(){
        sort(edges.begin(),edges.end());

        long long cost=0;

        for(auto &e:edges){
            if(find(e.u)!=find(e.v)){
                unionByRank(e.u,e.v);
                cost+=e.wt;
            }
        }

        return cost;
    }
};

int main(){

    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin>>N;

    vector<Planet> planets;

    for(int i=0;i<N;i++){
        int x,y,z;
        cin>>x>>y>>z;
        planets.push_back(Planet(i,x,y,z));
    }

    Graph graph(N);

    sort(planets.begin(), planets.end(),
        [](Planet &a, Planet &b){
            return a.x < b.x;
        });

    for(int i=0;i<N-1;i++){
        graph.addEdge(
            planets[i].id,
            planets[i+1].id,
            abs(planets[i].x-planets[i+1].x)
        );
    }

    sort(planets.begin(), planets.end(),
        [](Planet &a, Planet &b){
            return a.y < b.y;
        });

    for(int i=0;i<N-1;i++){
        graph.addEdge(
            planets[i].id,
            planets[i+1].id,
            abs(planets[i].y-planets[i+1].y)
        );
    }

    sort(planets.begin(), planets.end(),
        [](Planet &a, Planet &b){
            return a.z < b.z;
        });

    for(int i=0;i<N-1;i++){
        graph.addEdge(
            planets[i].id,
            planets[i+1].id,
            abs(planets[i].z-planets[i+1].z)
        );
    }

    cout<<graph.Kruskal()<<endl;

    return 0;
}
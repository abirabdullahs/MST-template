#include <bits/stdc++.h>
using namespace std;
class Planet{
    public:
    int id;
    int x;
    int y;
    int z;
};

class Edge{
public:
    Planet u, v;
    int wt;

    Edge(Planet u, Planet v, int wt){
        this -> u = u;
        this -> v = v;
        this -> wt = wt;
    }

    //comparator
    bool operator<(const Edge &other) const{
        return this->wt < other.wt;
    }
};

class Graph{
public:
    int V;
    vector<Edge> edges;
    vector<int> par, rank;

    Graph(int V){
        this -> V = V;

        for(int i = 0; i < V; i++){
            par.push_back(i);
            rank.push_back(0);
        }
    }

    void addEdge(Planet u, Planet v, int wt){
        edges.push_back(Edge(u,v,wt));
    }

    int find(int x){
        if(par[x] == x){
            return x;
        }

        return par[x] = find(par[x]);
    }

    void unionByRank(int a, int b){
        int parA = find(a);
        int parB = find(b);

        if(parA == parB){
            return;
        }

        if(rank[parA] == rank[parB]){
            par[parB] = parA;
            rank[parA]++;
        }
        else if(rank[parA] > rank[parB]){
            par[parB] = parA;
        }
        else{
            par[parA] = parB;
        }
    }

    void Kruskal(){
        sort(edges.begin(),edges.end());
        int mstCost = 0;

        for(int i = 0; i < edges.size(); i++){
            int parU = find(edges[i].u.id);
            int parV = find(edges[i].v.id);

            if(parU != parV){
                unionByRank(edges[i].u.id, edges[i].v.id);
                mstCost += edges[i].wt;
            }
        }

        cout << "Kruskal MST cost: " << mstCost << endl;
    }
    void getInfo(){
        for(int i = 0; i < V; i++){
            cout << par[i] << " ";
        }
        cout << endl;

        for(int i = 0; i < V; i++){
            cout << rank[i] << " ";
        }
        cout << endl;
    }
};
bool comparebyx(Planet u,Planet v){
    return u.x<v.x;
}

bool comparebyy(Planet u,Planet v){
    return u.y<v.y;
}
bool comparebyz(Planet u,Planet v){
    return u.z<v.z;
}
int main(){
    int n;
    cin>>n;

    Graph graph(n);
    vector<Planet> planets;
    for(int i=0;i<n;i++)
{
    Planet u;
    u.id=i;
    cin>>u.x>>u.y>>u.z;
    planets.push_back(u);
}    
sort(planets.begin(),planets.end(),comparebyx);
for(int i=0;i<n-1;i++){
graph.addEdge(planets[i],planets[i+1],abs(planets[i].x-planets[i+1].x));
}
sort(planets.begin(),planets.end(),comparebyy);
for(int i=0;i<n-1;i++){
graph.addEdge(planets[i],planets[i+1],abs(planets[i].y-planets[i+1].y));
}
sort(planets.begin(),planets.end(),comparebyz);
for(int i=0;i<n-1;i++){
graph.addEdge(planets[i],planets[i+1],abs(planets[i].z-planets[i+1].z));
}
graph.Kruskal();
graph.getInfo();
}
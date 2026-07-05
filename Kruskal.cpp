#include <bits/stdc++.h>
using namespace std;

class Edge{
public:
    int u, v, wt;

    Edge(int u, int v, int wt){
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

    void addEdge(int u, int v, int wt){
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
        int mstCost = 1;

        for(int i = 0; i < edges.size(); i++){
            int parU = find(edges[i].u);
            int parV = find(edges[i].v);

            if(parU != parV){
                unionByRank(edges[i].u, edges[i].v);
                mstCost *= edges[i].wt;
            }
        }

        cout << "Kruskal MST cost: " << mstCost << endl;
    }
};

int main(){
    int n,m;
    cin>>n>>m;
    Graph graph(n);

    for(int i=0;i<m;i++){
        int u,v,w;
        cin>>u>>v>>w;
        graph.addEdge(u-1,v-1,w);
    }

    graph.Kruskal();

    return 0;
}
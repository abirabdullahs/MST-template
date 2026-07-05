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

    bool operator<(const Edge &other) const{
        return this->wt < other.wt;
    }
};

class Graph{
public:
    int V;
    vector<Edge> edges;
    vector<int> par, rank;
    vector<bool> hasPower;

    Graph(int V){
        this -> V = V;
        hasPower = vector<bool>(V, false);

        for(int i = 0; i < V; i++){
            par.push_back(i);
            rank.push_back(0);
        }
    }

    void addEdge(int u, int v, int wt){
        edges.push_back(Edge(u, v, wt));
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
        sort(edges.begin(), edges.end());
        int mstCost = 0;

        for(int i = 0; i < edges.size(); i++){
            int parU = find(edges[i].u);
            int parV = find(edges[i].v);

            if(edges[i].u == edges[i].v){
                // FIXED: Use the root representative (parU) to keep state unified
                if(!hasPower[parU]){
                    mstCost += edges[i].wt;
                    hasPower[parU] = true;
                }
            }
            else if(parU != parV){
                if(!hasPower[parU] || !hasPower[parV]){
                    unionByRank(edges[i].u, edges[i].v);
                    mstCost += edges[i].wt;

                    int newPar = find(edges[i].u);
                    hasPower[newPar] = hasPower[parU] || hasPower[parV];
                }
            }
        }

        cout << "Kruskal MST cost: " << mstCost << endl;
    }
};

int main(){
    Graph graph(4);

    graph.addEdge(0, 0, 10);
    graph.addEdge(1, 1, 20);
    graph.addEdge(2, 2, 30);
    graph.addEdge(0, 1, 5);
    graph.addEdge(1, 2, 5);

    graph.Kruskal();

    return 0;
}

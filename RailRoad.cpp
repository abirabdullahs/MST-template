#include <bits/stdc++.h>
using namespace std;

class City{
public:
    int x, y;

    City(int x, int y){
        this->x = x;
        this->y = y;
    }
};

class Edge{
public:
    int u, v;
    double wt;

    Edge(int u, int v, double wt){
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

    void addEdge(int u,int v,double wt){
        edges.push_back(Edge(u,v,wt));
    }

    int find(int x){
        if(par[x]==x)
            return x;

        return par[x]=find(par[x]);
    }

    void unionByRank(int a,int b){
        int pa=find(a);
        int pb=find(b);

        if(pa==pb)
            return;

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

    void Kruskal(double r){
        sort(edges.begin(), edges.end());

        double roadCost = 0;
        double railCost = 0;
        int railEdges = 0;

        for(auto &e : edges){
            if(find(e.u)!=find(e.v)){
                unionByRank(e.u,e.v);

                if(e.wt<=r){
                    roadCost += e.wt;
                }
                else{
                    railCost += e.wt;
                    railEdges++;
                }
            }
        }

        cout << railEdges + 1 << " "
             << (int)round(roadCost) << " "
             << (int)round(railCost) << endl;
    }
};

int main(){

    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    double r;

    cin >> n >> r;

    vector<City> cities;

    for(int i=0;i<n;i++){
        int x,y;
        cin>>x>>y;
        cities.push_back(City(x,y));
    }

    Graph graph(n);

    for(int i=0;i<n;i++){
        for(int j=i+1;j<n;j++){

            double dx = cities[i].x - cities[j].x;
            double dy = cities[i].y - cities[j].y;

            double dist = sqrt(dx*dx + dy*dy);

            graph.addEdge(i,j,dist);
        }
    }

    graph.Kruskal(r);

    return 0;
}
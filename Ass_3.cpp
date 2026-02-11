#include<iostream>
#include<vector>
#include<unordered_map>
#include<queue>
#include<functional>
using namespace std;

class Graph {

private:

    unordered_map<int, vector<pair<int,int>>> adjList;
    int v, e;
    bool isDirected;
    int MstWeight;
    vector<bool> visited;

public:

    Graph() {

        cout << "Enter number of vertices and edges: ";
        cin >> v >> e;

        cout << "Is the graph directed? (Y/N): ";
        char ans;
        cin >> ans;

        if(ans == 'Y' || ans == 'y')
            isDirected = true;
        else
            isDirected = false;

        MstWeight = 0;

        visited.resize(v + 1, false);   // ✅ Correct
    }

    void takeInput(int u, int v, int w) {

        adjList[u].push_back({v, w});

        if(!isDirected) {
            adjList[v].push_back({u, w});
        }
    }

    void createGraph() {

        for(int i = 0; i < e; i++) {

            int u, v, w;

            cout << "Enter u: ";
            cin >> u;

            cout << "Enter v: ";
            cin >> v;

            cout << "Enter w: ";
            cin >> w;

            takeInput(u, v, w);
        }
    }

    void printGraph() {

        for(auto val : adjList) {

            cout << val.first << " --> ";

            for(auto edge : val.second) {

                cout << "{ " << edge.first
                     << " , " << edge.second << " } ";
            }

            cout << endl;
        }
    }

    void PrimMst(int src) {

        priority_queue<
            pair<int,int>,
            vector<pair<int,int>>,
            greater<pair<int,int>>
        > pq;   

        pq.push({0, src});

        cout << "MST Path: ";

        while(!pq.empty()) {

            auto p = pq.top();
            pq.pop();

            int wt = p.first;
            int node = p.second;

            if(visited[node]) continue;  

            visited[node] = true;
            MstWeight += wt;

            cout << node << " ";

            for(auto neigh : adjList[node]) {

                int node2 = neigh.first;
                int wt2 = neigh.second;

                if(!visited[node2]) {
                    pq.push({wt2, node2});
                }
            }
        }

        cout << endl;
        cout << "MST Weight: " << MstWeight << endl;
    }
};

int main() {

    Graph G1;

    G1.createGraph();
    G1.printGraph();

    cout << endl;

    G1.PrimMst(1);   // Start from node 1

    return 0;
}

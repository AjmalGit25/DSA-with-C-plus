#include <iostream>
#include <list>
#include <vector>
using namespace std;

class Graph {
	int V;
	list<int> *l;

public:
	Graph(int V) {
		this->V = V;
		l = new list<int>[V];
	}

	void addEdge (int u, int v) {
		l[u].push_back(v);
	}

	void displayEdge() {
		for (int i = 0; i < V; i++) {
			cout << i << " : ";
			for (int node : l[i]) {
				cout << node << " ";
			}
			cout << endl;
		}
	}

    // Cycle Detection using DFS ==================================
    bool isCycleDFS(int srcNode, vector<bool>& vis, vector<bool>& recPath) {
        vis[srcNode] = true;
        recPath[srcNode] = true;
        
        for (int node : l[srcNode]) {
            if (!vis[node]) {
                if (isCycleDFS(node, vis, recPath)) 
                    return true;
            }
            else if (recPath[node])
                return true;
        }
        
        recPath[srcNode] = false;
        return false;
    }
    
    bool isCycle() {
        vector<bool> vis(V, false);
        vector<bool> recPath(V, false);
        
        for (int i = 0; i < V; i++) {
            if (!vis[i]) {
                if (isCycleDFS(i, vis, recPath))
                    return true;
            }
        }
        
        return false;
    }
};

int main() {
	Graph g(4);

	g.addEdge(1, 0);
	g.addEdge(0, 2);
	g.addEdge(2, 3);
	g.addEdge(3, 0);
	
	cout << "\nDisplay Graph edges:\n";
	g.displayEdge();
	
	cout << "Is there Cycle: " << g.isCycle();

	return 0;
}
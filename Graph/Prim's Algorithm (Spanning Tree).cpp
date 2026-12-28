#include <iostream>
#include <vector>
#include <list>
#include <queue>
#include <stack>
using namespace std;

class Graph {
	int V;
	list<pair<int, int>> *l;

public:
	Graph (int V) {
		this->V = V;
		l = new list<pair<int, int>> [V];
	}

	void addEdge(int u, int v, int wt) {
		l[u].push_back({v, wt});      
		l[v].push_back({u, wt});      
	}

	void showEdge() {
		for (int u = 0; u < V; u++) {
			cout << u << " : ";
			for (auto [v, wt] : l[u]) {
				cout << "{" << v << "," << wt << "} ";
			}
			cout << endl;
		}
	}

	// BFS Traversal ==================================
	void bfs(int srcNode) {
		vector<bool> vis(V, false);
		queue<int> q;

		q.push(srcNode);
		vis[srcNode] = true;

		while (!q.empty()) {
			int curr = q.front();
			q.pop();

			cout << curr << " ";

			for (auto edge : l[curr]) {
			    int v = edge.first;
			    
				if (!vis[v]) {
					q.push(v);
					vis[v] = true;
				}
			}
		}
	}
    
    // Prim's Algorithm to find Spanning Tree ====================================
    int primMST (int srcNode) {
        vector<bool> inMST(V, false);															// MST Set
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;		// min-heap
		pq.push({0, srcNode});
		
		int mstCost = 0;
		
		while(!pq.empty()) {
		    int wt = pq.top().first;
		    int curr = pq.top().second;
		    pq.pop();
		    
		    if (!inMST[curr]) {
		        mstCost += wt;
		        inMST[curr] = true;
		        
		        for (auto [v, wt] : l[curr]) {
		            if (!inMST[v]) pq.push({wt, v});
		        }
		    }
		}
		
		return mstCost;
    }
};


int main() {
	Graph g(4);

	g.addEdge(0, 1, 10);
	g.addEdge(0, 2, 15);
	g.addEdge(0, 3, 30);
	g.addEdge(1, 3, 40);
	g.addEdge(2, 3, 50);

    cout << "\nDisplay Graph edges:\n";
	g.showEdge();

	cout << "\nBFS traversal from node 0: ";
	g.bfs (0);
	
	cout << "\nCost of Minimum Spanning tree: " << g.primMST (0);


	return 0;
}



/*

Prim's Algorithm is used to find a Minimum Spanning Tree (MST) of a connected, weighted, undirected graph.

A Spanning Tree is a subgraph that:
	1. Includes all vertices of the original graph.
	2. All vertices are connected.
	3. Contains no cycles.

In simple words, it connects all vertices without creating any cycle.


------------------------------------------------------------------------
Note:

vector -> supports indexing (arr[i]).
list -> use iterators or range-based loops (for (auto x : l[curr])).

*/
#include <iostream>
#include <list>
#include <vector>
#include <queue>
#include <climits>
#include <algorithm>
using namespace std;

class Graph {
	int V;
	list<pair<int, int>>* l;            // for Weighted Graph

public:
	Graph(int V) {
		this->V = V;
		l = new list<pair<int, int>> [V];
	}

	void addEdge(int u, int v, int wt) {
		l[u].push_back({v, wt});
		l[v].push_back({u, wt});
	}

	void showEdge() {
		for (int i = 0; i < V; i++) {
			cout << i << " : ";
			for (auto [node, wt] : l[i]) {
				cout << "{" << node << "," << wt << "} ";
			}
			cout << endl;
		}
	}

	void dijkstra(int srcNode, int destNode) {
		vector<int> dist(V, INT_MAX);
		dist[srcNode] = 0;

		vector<int> parent(V, -1);          // Store Path

		priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;                  // min-heap
		pq.push({0, srcNode});


		while(!pq.empty()) {
			int d = pq.top().first;
			int curr = pq.top().second;
			pq.pop();

			// Ignore outdated entries
			if (d > dist[curr]) continue;

			// Edge relaxation step
			for (auto [v, wt] : l[curr]) {
				if (dist[v] > d + wt) {
					dist[v] = d + wt;
					parent[v] = curr;   // Store previous vertex
					pq.push({dist[v], v});
				}
			}
		}

		cout << "\nPrint shortest distances: ";
		if (dist[destNode] == INT_MAX) {
			cout << "\nNo path exists!";
			return;
		}
		for (int i : dist) cout << i << " ";


		vector<int> path;
		while (destNode != -1) {
			path.push_back(destNode);
			destNode = parent[destNode];
		}

		reverse(path.begin(), path.end());

		cout << "\nPrint path to destination node: ";
		for (int i = 0; i < path.size(); i++)
			cout << path[i] << ((i != path.size() - 1) ? "->" : "");
	}
};

int main() {
	Graph g(6);

	g.addEdge(0, 1, 2);
	g.addEdge(0, 2, 4);
	g.addEdge(1, 2, 1);
	g.addEdge(1, 3, 7);
	g.addEdge(2, 4, 3);
	g.addEdge(3, 4, 2);
	g.addEdge(3, 5, 1);
	g.addEdge(4, 5, 5);

	g.showEdge();


	g.dijkstra(0, 3);

	return 0;
}

/*

Dijkstra's Algorithm is a graph algorithm used to find the shortest path from one source node to all other nodes in a weighted graph.
Dijkstra needs edge weights to calculate the shortest distance.

Dijkstra's algorithm works on both directed and undirected weighted graphs.


Time Complexity: O((V + E) log V)

priority_queue<int> pq;                             // max-heap
priority_queue<int, vector<int>, greater<int>> pq;  // min-heap


Dijkstra algo only finds the shortest distance between source node to destination node and stores it.
But to find the path where it passes through still remains our next work.
To find the path, we can use a 'parent' array.

*/

// Pure Dijkstra =============================================================
void dijkstra(int srcNode) {
	vector<int> dist(V, INT_MAX);
	dist[srcNode] = 0;

	priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq; 

	pq.push({0, srcNode});

	while(!pq.empty()) {
		int d = pq.top().first;
		int curr = pq.top().second;
		pq.pop();

		if (d > dist[curr]) continue;

		for (auto [v, wt] : l[curr]) {
			if (dist[v] > d + wt) {
				dist[v] = d + wt;
				pq.push({dist[v], v});
			}
		}
	}
	
	cout << "\nPrint shortest distances: ";
	for (int i : dist) cout << i << " ";
}


/*

Note:

vector -> supports indexing (arr[i]).
list -> use iterators or range-based loops (for (auto x : l[curr])).

*/

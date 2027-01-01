#include <iostream>
#include <list>
#include <vector>
#include <algorithm>
#include <climits>
using namespace std;

class Graph {
	int V;
	list<pair<int, int>> *l;

public:
	Graph (int V) {
		this->V = V;
		l = new list<pair<int, int>>[V];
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

	void bellmanFord(int srcNode) {
		vector<int> dist(V, INT_MAX);
		dist[srcNode] = 0;

		// Relax all edges V-1 times
		for (int i = 0; i < V - 1; i++) {
			for (int u = 0; u < V; u++) {

				for (auto [v, wt] : l[u]) {
					if (dist[u] != INT_MAX && dist[u] + wt < dist[v]) {

						dist[v] = dist[u] + wt;
					}
				}
			}
		}

		// Negative cycle detection
		for (int u = 0; u < V; u++) {
			for (auto [v, wt] : l[u]) {

				if (dist[u] != INT_MAX && dist[u] + wt < dist[v]) {

					cout << "\nNegative weight cycle detected!";
					return;
				}
			}
		}

		cout << "\nPrint shortest distances: ";
		for (int i : dist) cout << i << " ";
	}
};



int main() {
	Graph g(5);

	g.addEdge(0, 1, 2);
	g.addEdge(0, 2, 4);
	g.addEdge(1, 2, -4);		// (creates cycle)
	g.addEdge(1, 4, -1);
	g.addEdge(2, 3, 2);
	g.addEdge(4, 3, 4);

	g.showEdge();
    g.bellmanFord(0);

	return 0;
}


/*

Bellman-Ford is used to find the shortest path from one source node to all other nodes in a weighted graph, even when the graph contains negative edge weights.

It also detects negative-weight cycles.

Its main idea is different from Dijkstra:
Relax every edge repeatedly, up to V - 1 times.


*/
#include <iostream>
#include <list>
#include <vector>
#include <queue>
#include <climits>
#include <algorithm>
using namespace std;

class DisjointSetUnion {
public:
	vector<int> par, rank;

	DisjointSetUnion(int n) {
		par.resize(n);
		rank.resize(n, 0);

		for (int i = 0; i < n; i++) {
			par[i] = i;
		}
	}

	int find(int x) {
		if (par[x] == x) return x;

		return par[x] = find(par[x]);			// Path Compression
	}

	void unionByRank(int a, int b) {
		int parA = find(a);
		int parB = find(b);

		if (parA == parB) return;

		if (rank[parA] == rank[parB]) {
			par[parB] = parA;
			rank[parA]++;
		}
		else if (rank[parA] > rank[parB]) {
			par[parB] = parA;
		}
		else {
			par[parA] = parB;
		}
	}

	void getInfo() {
		cout << "\nParent vector: ";
		for (int x : par) cout << x << " ";

		cout << "\nRank vector: ";
		for (int x : rank) cout << x << " ";
	}
};

class Graph {
	int V;
	list<pair<int, int>> *l;
	vector<vector<int>> edges;

public:
	Graph(int V) {
		this->V = V;
		l = new list<pair<int, int>>[V];
	}

	void addEdge(int u, int v, int wt) {
		l[u].push_back({v, wt});
		l[v].push_back({u, wt});

		edges.push_back({u, v, wt});
	}

	void showEdge() {
		for (int i = 0; i < V; i++) {
			cout << i << " : ";

			for (auto [v, wt] : l[i]) {
				cout << "{" << v << ", " << wt << "} ";
			}
			cout << endl;
		}
	}

	// --------------------------
	// DFS Traversal
	// --------------------------
	void dfsHelper(int srcNode, vector<bool>& vis) {
		vis[srcNode] = true;

		cout << srcNode << " ";

		for(auto [v, wt] : l[srcNode]) {
			if (!vis[v]) {
				dfsHelper(v, vis);
			}
		}
	}

	void dfs(int srcNode) {
		vector<bool> vis(V, false);

		dfsHelper(srcNode, vis);
	}

	// --------------------------
	// BFS Traversal
	// --------------------------
	void bfs(int srcNode) {
		vector<bool> vis(V, false);
		queue<int> q;

		q.push(srcNode);
		vis[srcNode] = true;

		while(!q.empty()) {
			int curr = q.front();
			q.pop();

			cout << curr << " ";

			for (auto [v, wt] : l[curr]) {
				if (!vis[v]) {
					q.push(v);
					vis[v] = true;
				}
			}
		}
	}

	// --------------------------
	// Cycle Detection using DFS
	// --------------------------
	bool isCycleDFS(int srcNode, vector<bool>& vis, int par) {
		vis[srcNode] = true;

		for(auto [v, wt] : l[srcNode]) {
			if (!vis[v]) {
				if (isCycleDFS(v, vis, srcNode)) return true;
			}
			else if (v != par) return true;
		}

		return false;
	}

	bool isCycle() {
		vector<bool> vis(V, false);

		for (int i = 0; i < V; i++) {
			if (!vis[i])
				if (isCycleDFS(i, vis, -1)) return true;
		}

		return false;
	}

	// --------------------------
	// Cycle Detection using BFS
	// --------------------------
	bool isCycleBFS(int srcNode, vector<bool>& vis, int par) {
		queue<pair<int, int>> q;
		q.push({srcNode, -1});

		vis[srcNode] = true;

		while(!q.empty()) {
			int curr = q.front().first;
			int par = q.front().second;
			q.pop();

			for (auto [v, wt] : l[curr]) {
				if (!vis[v]) {
					q.push({v, curr});
					vis[v] = true;
				}
				else if (v != par) return true;
			}
		}

		return false;
	}

	bool isCycle2() {
		vector<bool> vis(V, false);

		for (int i = 0; i < V; i++) {
			if (!vis[i])
				if (isCycleBFS(i, vis, -1)) return true;
		}

		return false;
	}

    // --------------------------
	// Kruskal's Algorithm          Overall TC: O(E log E)
	// --------------------------
	int kruskalMST() {

		sort (edges.begin(), edges.end(), [](const vector<int>& a, const vector<int>& b) {
			return a[2] < b[2];
		});                         // TC: O(E log E)

		DisjointSetUnion dsu(V);    // TC: O(E alpha(V))

		int mstCost = 0;
		int edgesUsed = 0;

		for (auto edge : edges) {

			int u = edge[0];
			int v = edge[1];
			int wt = edge[2];

			if (dsu.find(u) != dsu.find(v)) {

				dsu.unionByRank(u, v);

				mstCost += wt;
				edgesUsed++;

				if (edgesUsed == V - 1) break;
			}
		}

		if (edgesUsed != V - 1) return -1;

		return mstCost;
	}
};

int main() {
	Graph g(4);

	g.addEdge(0, 1, 10);
	g.addEdge(0, 3, 5);
	g.addEdge(0, 2, 6);
	g.addEdge(1, 3, 15);
	g.addEdge(3, 2, 4);

	cout << "\nDisplay Graph edges:\n";
	g.showEdge();

	cout << "\nDFS traversal from node 0: ";
	g.dfs(0);

	cout << "\nBFS traversal from node 0: ";
	g.bfs(0);

	cout << "\nIs there cycle in Graph: " << g.isCycle();
	cout << "\nIs there cycle in Graph: " << g.isCycle2();
	
	cout << "\nMinimum cost to connect all nodes in Graph: " << g.kruskalMST();

	return 0;
}



/*

Kruskal's Algorithm is a Greedy Algorithm

How it works:
	Pick the cheapest available edge, but don't select it if it creates a cycle.


Kruskal's Algorithm is used to find a Minimum Spanning Tree (MST) of a connected, weighted, undirected graph.

A Spanning Tree is a subgraph that:
	1. Includes all vertices of the original graph.
	2. All vertices are connected.
	3. Contains no cycles.

In simple words, it connects all vertices without creating any cycle.

-------------------------------------------------------------
Time Complexity: O(E log E)

*/
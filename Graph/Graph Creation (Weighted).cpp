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

};

class Graph {
	int V;
	list<pair<int, int>> *l;

public:
	Graph(int V) {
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

			for (auto [v, wt] : l[i]) {
				cout << "{" << v << ", " << wt << "} ";
			}
			cout << endl;
		}
	}

	// DFS Traversal ==================================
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

	// BFS Traversal ==================================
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
};

int main() {
	Graph g(4);

	g.addEdge(0, 1, 10);
	g.addEdge(0, 3, 5);
	g.addEdge(0, 2, 6);
	g.addEdge(1, 3, 15);
	g.addEdge(3, 2, 4);

	g.showEdge();

	g.bfs(3);

	return 0;
}
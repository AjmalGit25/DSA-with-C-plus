#include <iostream>
#include <vector>
#include <list>
#include <queue>
#include <stack>
using namespace std;

class Graph {
	int V;
	list<int> *l;

public:
	Graph (int V) {
		this->V = V;
		l = new list<int> [V];
	}

	void addEdge(int u, int v) {
		l[u].push_back(v);      // Directed Graph
		// 		l[v].push_back(u);
	}

	void printAdjList() {
		for (int i = 0; i < V; i++) {
			cout << i << " : ";
			for (int v : l[i]) {
				cout << v << " ";
			}
			cout << endl;
		}
	}

	// BFS Traversal ==================================
	void bfs(int srcNode) {
		queue<int> q;
		vector<bool> vis(V, false);

		q.push(srcNode);
		vis[srcNode] = true;

		while (!q.empty()) {
			int curr = q.front();
			q.pop();

			cout << curr << " ";

			for (int node : l[curr]) {
				if (!vis[node]) {
					q.push(node);
					vis[node] = true;
				}
			}
		}
	}

	// Topological Sorting using DFS ==================================
	void topoSortDFS(int srcNode, vector<bool>& vis, stack<int>& st) {
		vis[srcNode] = true;

		for (int node : l[srcNode]) {
			if (!vis[node]) {
				topoSortDFS(node, vis, st);
			}
		}

		st.push(srcNode);
	}

	void topoSort() {
		vector<bool> vis(V, false);
		stack<int> st;

		for (int i = 0; i < V; i++) {
			if (!vis[i]) {
				topoSortDFS(i, vis, st);
			}
		}

		while (!st.empty()) {
			cout << st.top() << " ";
			st.pop();
		}
	}


    // Topological Sorting using Kahn's Algo ==================================
	void kahnAlgo() {

		vector<int> indegree(V, 0);

		// Calculate indegrees
		for (int u = 0; u < V; u++) {
			for (int v : l[u]) {
				indegree[v]++;
			}
		}

		queue<int> q;

		// Push vertices with indegree 0
		for (int i = 0; i < V; i++) {
			if (indegree[i] == 0)
				q.push(i);
		}

		vector<int> ans;

		while (!q.empty()) {

			int curr = q.front();
			q.pop();

			ans.push_back(curr);

			for (int v : l[curr]) {

				indegree[v]--;

				if (indegree[v] == 0)
					q.push(v);
			}
		}

		// Cycle detection
		if (ans.size() != V) {
			cout << "Cycle detected!";
			return;
		}

		for (int i : ans) cout << i << " ";
	}
};



int main() {
	Graph g(6);

	g.addEdge(3, 1);
	g.addEdge(2, 3);
	g.addEdge(4, 0);
	g.addEdge(4, 1);
	g.addEdge(5, 0);
	g.addEdge(5, 2);

	g.printAdjList();

	cout << "\nBFS traversal from node 0: ";
	g.bfs (0);

	cout << "\nTopological Sort: ";
	g.topoSort();
	
	cout << "\nTopological Sort using Kahn's Algo: ";
	g.kahnAlgo();


	return 0;
}


/*

Kahn's Algorithm is a BFS-based algorithm used to perform Topological Sorting of a Directed Acyclic Graph (DAG).


*/
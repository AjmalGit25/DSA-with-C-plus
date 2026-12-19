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
	
	// Cycle Detection using BFS ==================================
	// to complete)
	
	// Topological Sorting using DFS ==================================
	void topoSortDFS(int srcNode, vector<bool>& vis, stack<int>& st) {
	    vis[srcNode] = true;
	    
	    for (int node : l[srcNode]) {
	        if (!vis[srcNode]) {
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
	
// 	cout << "\nDFS traversal from node 0: ";
// 	g.dfs (0);
	
	cout << "\nIs there Cycle: " << g.isCycle ();
	
	cout << "\nTopological Sort: ";
	g.topoSort();
	

	return 0;
}

/*

Topological Sorting is a linear ordering of vertices in a Directed Acyclic Graph (DAG) 
such that for every directed edge u -> v, vertex u appears before vertex v.

A graph can have multiple valid topological orderings.


*/

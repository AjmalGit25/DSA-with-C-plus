#include <iostream>
#include <vector>
#include <list>
#include <queue>
using namespace std;

class Graph {
	int V;
	list<int> *l;

public:
	Graph (int V) {
		this->V = V;
		l = new list<int> [V];
	}
	
	//	Add Edge ==================================
	void addEdge(int u, int v) {
		l[u].push_back(v);
		l[v].push_back(u);
	}

	void printAdjList() {
		for (int i = 0; i < V; i++) {
			cout << i << " : ";
			for (int node : l[i]) {
				cout << node << " ";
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
	
	// DFS Traversal ==================================
	void dfsHelper(int srcNode, vector<bool>& vis) {
	    cout << srcNode << " ";
	    vis[srcNode] = true;
	    
	    for (int node : l[srcNode]) {
	        if (!vis[node]) {
	            dfsHelper(node, vis);
	        }
	    }
	}
	
	void dfs(int srcNode) {
	    vector<bool> vis(V, false);
	    
	    dfsHelper(srcNode, vis);
	}
	
	// Cycle Detection using DFS ==================================
	bool cycleHelper (int srcNode, vector<bool>& vis, int par) {
	    vis[srcNode] = true;
		
		for (int node : l[srcNode]) {
		    if (!vis[node]) 
		        if (cycleHelper(node, vis, par)) return true;
		    
		    else if (node != par)
		        return true;
		}
		
		return false;
	}
	
	bool isCycle () {
	    vector<bool> vis(V, false);
	    
	    for (int i = 0; i < V; i++) {
		    if (!vis[i]) 
		        if (cycleHelper(i, vis, -1)) return true;
		}
		
		return false;
	}
	
	// Cycle Detection using BFS ==================================
	bool cycleHelper(int srcNode, vector<bool>& vis) {
	    queue<pair<int, int>> q;
	    q.push({srcNode, -1});
	    
	    vis[srcNode] = true;
	    
	    while (!q.empty()) {
			int curr = q.front().first;
			int par = q.front().second;
			q.pop();

			for (int node : l[curr]) {
				if (!vis[node]) {
					q.push({node, curr});
					vis[node] = true;
				}
				else if (node != par) {
				    return true;
				}
			}
		}
		
		return false;
	}
	
	bool isCycle() {
		vector<bool> vis(V, false);
		
		for (int i = 0; i < V; i++) {
		    if (!vis[i]) 
		        if (cycleHelper(i, vis)) return true;
		}
		
		return false;
	}
};

int main() {
	Graph g(5);

	g.addEdge(0, 1);
	g.addEdge(0, 2);
	g.addEdge(0, 3);
	g.addEdge(1, 2);
	g.addEdge(2, 3);
	g.addEdge(3, 4);
	
	cout << "\nDisplay Graph edges:\n";
	g.printAdjList();

	cout << "\nBFS traversal from node 0: ";
	g.bfs (0);
	
	cout << "\nDFS traversal from node 0: ";
	g.dfs (0);
	
	cout << "\nIs there Cycle: " << g.isCycle ();

	return 0;
}
// CS 2414 Lab 11 — BFS paths
// Full adjacency-list Graph is given.
// Standard DFS and BFS (visit order) are given.
// TODO: implement bfsPath that reconstructs a shortest path
// from source to destination (or report that none exists).

#include <iostream>
#include <vector>
#include <list>
#include <queue>
#include <algorithm>

using namespace std;

class Graph {
    int n;
    vector<list<int>> adj;

    void dfsUtil(int v, vector<bool>& visited, vector<int>& order) const;

public:
    explicit Graph(int n);

    void addEdge(int u, int v);                 // undirected
    void dfs(int start, vector<int>& order) const;   // visit order
    void bfs(int start, vector<int>& order) const;   // visit order

    // Implement this method starting in Line 86
    // Fill path with the sequence of vertices from src to dest (inclusive).
    // The path must be a shortest path (fewest edges).
    // Return true if a path exists, false otherwise.
    bool bfsPath(int src, int dest, vector<int>& path) const;

    void print() const;
};

Graph::Graph(int n) : n(n), adj(n) {}

void Graph::addEdge(int u, int v) {
    if (u < 0 || u >= n || v < 0 || v >= n || u == v) return;
    if (find(adj[u].begin(), adj[u].end(), v) == adj[u].end()) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
}

void Graph::dfsUtil(int v, vector<bool>& visited, vector<int>& order) const {
    visited[v] = true;
    order.push_back(v);
    for (int w : adj[v])
        if (!visited[w])
            dfsUtil(w, visited, order);
}

void Graph::dfs(int start, vector<int>& order) const {
    order.clear();
    vector<bool> visited(n, false);
    if (start >= 0 && start < n)
        dfsUtil(start, visited, order);
    for (int i = 0; i < n; ++i)
        if (!visited[i])
            dfsUtil(i, visited, order);
}

void Graph::bfs(int start, vector<int>& order) const {
    order.clear();
    vector<bool> visited(n, false);
    queue<int> q;
    if (start < 0 || start >= n) return;
    visited[start] = true;
    q.push(start);
    while (!q.empty()) {
        int v = q.front(); q.pop();
        order.push_back(v);
        for (int w : adj[v]) {
            if (!visited[w]) {
                visited[w] = true;
                q.push(w);
            }
        }
    }
}

// ---------- TODO: implement path version ----------

bool Graph::bfsPath(int src, int dest, vector<int>& path) const {
    path.clear();
    // TODO: handle invalid indices or src == dest (return true with single-vertex path)
	if (src < 0 || src >= n || dest < 0 || dest >= n)
		return false;

	if (src == dest) {
		path.push_back(src);
		return true;
	}

    // TODO: create visited and parent arrays (parent initialized to -1)
	vector<bool> visited(n, false);
	vector<int> parent(n, -1);
	
    // TODO: create a queue and start BFS from src (mark visited, push)
	queue<int> q;
	visited[src] = true;
	q.push(src);
	
    // TODO: while the queue is not empty
    //         pop a vertex v
    //         for each neighbor w of v
    //           if w has not been visited
    //             mark it visited
    //             set parent[w] = v
    //             if w == dest, reconstruct the path (walk parents from dest to src,
    //                           reverse it, store in path) and return true
    //             otherwise push w onto the queue
	//HINT: you can reserve the path using the reserve function from the algorithm library
	while (!q.empty()) {
		int v = q.front();
		q.pop();

		for (int w : adj[v]) {
			if (!visited[w]) {
				visited[w] = true;
				parent[w] = v;

				if (w == dest) {
					int current = dest;
					path.reserve(n);

					while (current != -1) {
						path.push_back(current);
						current = parent[current];
					}

					reverse(path.begin(), path.end());
					return true;
				}
				q.push(w);
			}
		}
	}

	// TODO: if the loop ends without finding dest, return false	
    return false;
}

void Graph::print() const {
    for (int i = 0; i < n; ++i) {
        cout << i << ":";
        for (int w : adj[i]) cout << " " << w;
        cout << "\n";
    }
}

// ---------- main reads graph and queries from stdin (do not change) ----------
int main() {
    int n, m;
    if (!(cin >> n >> m)) return 1;
    Graph g(n);
    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;
        g.addEdge(u, v);
    }

    cout << "Adjacency lists:\n";
    g.print();

    vector<int> order;
    g.dfs(0, order);
    cout << "\nDFS visit order from 0:";
    for (int v : order) cout << " " << v;
    cout << "\n";

    g.bfs(0, order);
    cout << "BFS visit order from 0:";
    for (int v : order) cout << " " << v;
    cout << "\n\n";

    int q;
    cin >> q;
    for (int i = 0; i < q; ++i) {
        int src, dest;
        cin >> src >> dest;
        vector<int> path;
        cout << "Path " << src << " -> " << dest << "\n";

        if (g.bfsPath(src, dest, path)) {
            cout << "  BFS:";
            for (int v : path) cout << " " << v;
            cout << "\n";
        } else {
            cout << "  BFS: none\n";
        }
        cout << "\n";
    }

    return 0;
}

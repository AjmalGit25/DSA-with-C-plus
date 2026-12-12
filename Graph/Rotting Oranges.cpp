int orangesRotting(vector<vector<int>>& grid) {
	int n = grid.size();
	int m = grid[0].size();
	int ans = 0;
	vector<vector<bool>> vis(n, vector<bool>(m, false));
	queue<pair<pair<int, int>, int>> q;  // ((i, j), time)

	// Pushing all sources in q
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < m; j++) {
			if (grid[i][j] == 2) {
				q.push({{i, j}, 0});
				vis[i][j] = true;
			}
		}
	}

	// bfs
	while(!q.empty()) {
		int i = q.front().first.first;
		int j = q.front().first.second;
		int time = q.front().second;
		q.pop();

		ans = max(ans, time);

		if (i - 1 >= 0 && !vis[i-1][j] && grid[i-1][j] == 1) {  // top
			q.push({{i - 1, j}, time+1});
			vis[i - 1][j] = true;
		}

		if (j + 1 < m && !vis[i][j+1] && grid[i][j+1] == 1) {  // right
			q.push({{i, j+1}, time+1});
			vis[i][j+1] = true;
		}

		if (i + 1 < n && !vis[i+1][j] && grid[i+1][j] == 1) {  // bottom
			q.push({{i+1, j}, time+1});
			vis[i+1][j] = true;
		}

		if (j - 1 >= 0 && !vis[i][j-1] && grid[i][j-1] == 1) {  // left
			q.push({{i, j-1}, time+1});
			vis[i][j-1] = true;
		}
	}

	// check for fresh orange
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < m; j++) {
			if (grid[i][j] == 1 && !vis[i][j]) {
				return -1;
			}
		}
	}

	return ans;
}

/*

Problem: Leetcode 994

You are given an m x n grid where each cell can have one of three values:

0 representing an empty cell,
1 representing a fresh orange, or
2 representing a rotten orange.
Every minute, any fresh orange that is 4-directionally adjacent to a rotten orange becomes rotten.


*/
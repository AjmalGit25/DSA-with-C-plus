void dfs(int i, int j, vector<vector<char>>& grid, vector<vector<bool>>& vis, int n, int m) {
	if (i < 0 || j < 0 || i >= n || j >= m || grid[i][j] == 'W' || vis[i][j])
		return;

	vis[i][j] = true;

	// Horizonal-Vertical Directions
	dfs(i-1, j, vis, grid, n, m);   // top
	dfs(i, j+1, vis, grid, n, m);   // right
	dfs(i+1, j, vis, grid, n, m);   // bottom
	dfs(i, j-1, vis, grid, n, m);   // left

	// Diagonal Directions
	dfs(i-1, j-1, grid, vis, n, m); // top-left
	dfs(i-1, j+1, grid, vis, n, m); // top-right
	dfs(i+1, j-1, grid, vis, n, m); // bottom-left
	dfs(i+1, j+1, grid, vis, n, m); // bottom-right
}

int countIslands(vector<vector<char>>& grid) {
	int islands = 0;
	int n = grid.size();
	int m = grid[0].size();

	vector<vector<bool>> vis(n, vector<bool>(m, false));

	for (int i = 0; i < n; i++) {
		for (int j = 0; j < m; j++) {
			if (grid[i][j] == 'L' && !vis[i][j]) {
				dfs(i, j, grid, vis, n, m);
				islands++;
			}
		}
	}

	return islands;
}
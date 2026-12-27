class Solution {
public:
    int n, m;
    int findMaxFish(vector<vector<int>>& grid) {
        n = grid.size(), m = grid[0].size();
        int res{};
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++)
                if (grid[i][j] != 0)
                    res = max(res, bfs(grid, i, j));
        return res;
    }
    int bfs(vector<vector<int>>& grid, int x, int y) {
        int val{grid[x][y]};
        grid[x][y] = 0;
        int dx[] = {0, 0, 1, -1};
        int dy[] = {1, -1, 0, 0};
        for (int i = 0; i < 4; i++) {
            int rx = dx[i] + x;
            int ry = dy[i] + y;
            if (rx >= 0 && rx < n && ry >= 0 && ry < m && grid[rx][ry] != 0)
                val += bfs(grid, rx, ry);
        }
        return val;
    }
};
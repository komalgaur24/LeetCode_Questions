int countPyramids(int** grid, int gridSize, int* gridColSize) {
    int n = gridSize, m = gridColSize[0];
    
    // Step 1: Precompute consecutive 1s ending at (i, j) in each row
    for (int i = 0; i < n; i++) {
        for (int j = 1; j < m; j++) {
            if (grid[i][j] == 1) {
                grid[i][j] += grid[i][j - 1];
            }
        }
    }
    
    int ans = 0;
    
    // Step 2: Count upright pyramids expanding downward from apex (i, j)
    for (int i = 0; i < n - 1; i++) {
        for (int j = 1; j < m - 1; j++) {
            if (grid[i][j] == 0) continue;
            
            int count = 0;
            for (int k = 1; i + k < n && j + k < m && j - k >= 0; k++) {
                if (grid[i + k][j + k] < 1 + (2 * k)) break;
                count++;
            }
            ans += count;
        }
    }
    
    // Step 3: Count inverse pyramids expanding upward from apex (i, j)
    for (int i = n - 1; i > 0; i--) {
        for (int j = 1; j < m - 1; j++) {
            if (grid[i][j] == 0) continue;
            
            int count = 0;
            for (int k = 1; i - k >= 0 && j + k < m && j - k >= 0; k++) {
                if (grid[i - k][j + k] < 1 + (2 * k)) break;
                count++;
            }
            ans += count;
        }
    }
    
    return ans;
}
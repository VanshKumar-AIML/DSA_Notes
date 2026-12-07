#include<iostream>
#include<vector>
#include<climits>
#include<algorithm>
using namespace std;

int nt(int n,vector<vector<int>> p) {       // ninja training
    vector<vector<int>> dp(n, vector<int>(4,0));
    dp[0][0] = max(p[0][1],p[0][2]);
    dp[0][1] = max(p[0][0],p[0][2]);
    dp[0][2] = max(p[0][0],p[0][1]);
    dp[0][3] = max(p[0][1],max(p[0][1],p[0][2]));

    for(int i=1; i<n;i++) {
        for(int j=0; j<4; j++) {
            dp[i][j] = 0;
            int maxi = 0;
            for(int k=0; k<3; k++) {
                if(k != j) {
                    int point = p[i][j] + dp[i-1][j];
                    maxi = max(maxi,point);
                }
            }
            dp[i][j] = maxi;
        }
    }
    
    return dp[n-1][3];
}

int uniqueP(int n,int m) {        // unique path
    vector<vector<int>> dp(n,vector<int>(m));
    for(int i=0; i<n; i++) {
        for(int j=0; j<m; j++) {
            if(i==0 && j==0)
                dp[i][j] = 1;
            else {
                int up=0, left=0; 
                if(i > 0)
                    up = dp[i-1][j];
                if(j > 0)
                    left = dp[i][j-1];
                dp[i][j] = up + left;
            }
        }
    }

    return dp[n-1][m-1];
}

int uniqueP2(vector<vector<int>> grid) {        // 1 -> obstacle 
    int n = grid.size();
    int m = grid[0].size();

    if(grid[0][0] == 1 || grid[n-1][m-1] == 1)
        return 0;

    vector<vector<int>> dp(n,vector<int>(m));
    for(int i=0; i<n; i++) {
        for(int j=0; j<m; j++) {
            if(i==0 && j==0)
                continue;

            if(grid[i][j] == 1)
                dp[i][j];

            else {
                int up=0, left=0;
                if(i>0)
                    up = dp[i-1][j];
                if(j>0)
                    left = dp[i][j-1];
                dp[i][j] = up+left;
            }
        }
    }

    return dp[n-1][m-1];
}

int minPathSum(vector<vector<int>> grid) {
    int n = grid.size();
    int m = grid[0].size();

    if(n==0 && m==0)
        return 0;
    if(n==1 && m==1)
        return grid[0][0];

    vector<vector<int>> dp(n,vector<int>(m));
    for(int i=0; i<n; i++) {
        for(int j=0; j<m; j++) {
            if(i==0 && j==0)
                dp[i][j] = grid[i][j];
            else {
                int up = INT_MAX,left = INT_MAX;
                if(i>0)
                    up = grid[i][j]+dp[i-1][j];
                if(j>0)
                    left = grid[i][j]+dp[i][j-1];
                dp[i][j] = min(up,left);
            }
        }
    }

    return dp[n-1][m-1];
}

int minfall(vector<vector<int>> grid) {
    int n = grid.size();
    int m = grid[0].size();
    vector<vector<int>> dp(n, vector<int>(m,0));
    for(int i=0; i<m; i++) 
        dp[0][i] = grid[0][i];

    for(int i=1; i<n; i++) {
        for(int j=0; j<m; j++) {
            int d = grid[i-1][j];

            int rd = INT_MAX;
            if(j > 0)
                rd = grid[i-1][j-1];

            int ld = INT_MAX;
            if(j < m-1)
                ld = grid[i-1][j+1];

            dp[i][j] = min({d,rd,ld})+dp[i-1][j];
        }
    }

    return *min_element(dp[n-1].begin(),dp[n-1].end());
}

int cherry(vector<vector<int>> grid) {
    
}

int main() {
    // cout << uniqueP(2,2);
    vector<vector<int>> g = {{1,1},{2,1}};
    cout << minfall(g);
    return 0;
}
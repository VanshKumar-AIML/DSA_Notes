#include<iostream>
#include<vector>
#include<climits>
using namespace std;

int mcm(vector<int> arr) {      // matrix chain multiply
    int n = arr.size();
    vector<vector<int>> dp(n,vector<int>(n,0));
    for(int i=0; i<n; i++)
        dp[i][i] = 0;

    for(int i=n-1; i>=1; i--) {
        for(int j=i+1; j<n; j++) {
            int m = 1e9;
            for(int idx=i; idx<j; idx++) {
                int c = arr[i-1]*arr[idx]*arr[j+1] + dp[i][idx-1] + dp[idx+1][j];
                m = min(c,m);
            }
            dp[i][j] = m;
        }
    }

    return dp[1][n-1];
}

int minimumCutCost(vector<int> arr) {
    int n = arr.size();
    vector<vector<int>> dp(n+2,vector<int>(n+2,0));
    arr.push_back(n);
    arr.insert(arr.begin(),1);

    for(int i=n; i>=1; i--) {
        for(int j=0; j<=n; j++) {
            if(i>j)
                continue;
            int mc = 1e9;
            for(int idx=i; idx<j; idx++) {
                int c = arr[j+1] - arr[i-1] +dp[i][idx-1]+dp[idx+1][j];
                mc = min(mc,c);
            }
            dp[i][j] = mc;
        }
    }

    return dp[1][n];
}

int burstBaloon(vector<int> v) {
    int n = v.size();
    vector<vector<int>> dp(n+1,vector<int>(n+1,0));
    v.push_back(1);
    v.insert(v.begin(),1);

    for(int i=n; i>=1; i--) {
        for(int j=1; j<=n; j++) {
            if(i>j)
                continue;
            int m = -1e9;
            for(int idx=i; idx<=j; idx++) {
                int c = v[i-1]*v[idx]*v[j+1] + dp[i][idx-1]+dp[idx+1][j];
                m = max(m,c);
            }
            dp[i][j] = m;
        }
    }

    return dp[1][n];
}

int booleanEvaluation(string s) {
    int n = s.length();
    long long m = 1000000007;
    vector<vector<vector<long long>>> dp(n,vector<vector<long long>>(n,vector<long long>(2,0)));
    for(int i=0; i<n; i+=2) {
        dp[i][i][0] = (s[i] == 'F');
        dp[i][i][1] = (s[i] == 'T');
    }

    for(int i=n-1; i>=0; i-=2) {
        for(int j=i+2; j<n; j+=2) {
            for(int ist=0; ist<2; ist++) {
                long long w = 0;

                for(int idx=i+1; idx<j; idx+=2) {
                    long long lt = dp[i][idx-1][1];
                    long long lf = dp[i][idx-1][0];
                    long long rt = dp[idx+1][j][1];
                    long long rf = dp[idx+1][j][0];

                    if(s[idx] == '&') {
                        if(ist)
                            w = (w + (lt*rt)%m)%m;
                        else
                            w = (w+ (lf*rf)%m + (lf*rt)%m + (lt*rf)%m)%m;
                    }
                    else if(s[idx] == '|') {
                        if(ist)
                            w = (w+ (lt*rt)%m + (lt*rf)%m + (lf+rt)%m)%m;
                        else
                            w = (w+ (lf*rf)%m)%m;
                    }
                    else 
                        if(ist)
                            w = (w+ (lt*rf)%m + (lf*rt)%m)%m;
                        else
                            w = (w+ (lt*rt)%m + (lf*rf)%m)%m;
                }

                dp[i][j][ist] = w;
            }
        }
    }

    return dp[0][n-1][1];       // dp[0][n-1][0] = all false cases
}

bool isp(int l,int r,string s) {
    while(l<r) {
        if(s[l] != s[r])
            return false;
        l++;
        r--;
    }
    return true;
}

int pp(string s) {      // palindromic partition - II
    int n = s.length();
    vector<int> dp(n,0);
    dp[n] = 0;

    for(int i=n-1; i>=0; i--) {
        int mc = 1e9;
        for(int j=i; j<n; j++) {
            if(isp(i,j,s)) {
                int c = 1+dp[j+1];
                mc = min(mc,c);
            }
        }
        dp[i] = mc;
    }

    return dp[0];
}

int maximumSumPartition(vector<int>& nums,int k) {
    int n = nums.size();
    vector<int> dp(n,0);

    for(int i=n-1; i>=0; i--) {
        int l=0; 
        int m = INT_MIN;
        int ans = INT_MIN;

        for(int j=i; j<min(i+k,n); j++) {
            l++;
            m = max(m,nums[j]);
            int s = l*m + dp[j+1];
            int ans = max(s,ans);
        }

        dp[i] = ans;
    }

    return dp[0];
}

int numberOfSquareMatrices(vector<vector<int>> grid) {
    int n = grid.size();
    int m = grid[0].size();
    vector<vector<int>> dp(n,vector<int>(m,0));

    for(int i=0; i<n; i++)
        dp[i][0] = grid[i][0];
    for(int j=0; j<m ; j++)
        dp[0][j] = grid[0][j];

    for(int i=1; i<n; i++) {
        for(int j=1; j<m; j++) {
            if(grid[i][j] == 0)
                dp[i][j] = 0;
            else
                dp[i][j] = 1+ min(dp[i-1][j],dp[i][j-1],dp[i-1][j-1]);
        }
    }

    int ans = 0;
    for(int i=0; i<n; i++)
        for(int j=0; j<m; j++)
            ans += dp[i][j];

    return ans;
}

int main() {

}

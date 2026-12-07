#include<iostream>
#include<vector>
#include<algorithm>
#include<climits>
using namespace std;

int subsetsum(vector<int> v, int k) {
    int n = v.size();
    vector<vector<bool>> dp(n,vector<bool>(k+1,false));
    for(int i=0; i<n; i++)
        dp[i][0] = true;
    dp[0][v[0]] = true;

    for (int i=1; i<n; i++) {
        for(int j=1; j <= k; j++) {
            bool nt = dp[i-1][j];
            bool t = false;
            if (v[i] <= j)
                t = dp[i-1][j-v[i]];

            dp[i][j] = t || nt;
        }
    }

    return dp[n-1][k];
}

int countss(vector<int> v,int k) {
    int n = v.size();
    vector<vector<int>> dp(n,vector<int>(k+1,0));
    for(int i=0; i<n; i++)
        dp[i][0] = 1;
    if(v[0] <= k)
        dp[0][v[0]] = 1;

    for(int i=1; i<n; i++) {
        for(int j=1; j<=k; j++) {
            int nt = dp[i-1][j];
            int t = 0;
            if(v[i] <= j)
                t = dp[i-1][j-v[i]];

            dp[i][j] = nt+t;
        }
    }

    return dp[n-1][k];
}

int partitionSS(vector<int> v) {
    int ts = 0;
    for(int i=0; i<v.size(); i++)
        ts += v[i];
    
    return countss(v,ts/2);
}

int partionSSMinSumDiff(vector<int> v,int k) {
    int n = v.size();
    vector<vector<bool>> dp(n,vector<bool>(k+1,false));
    for(int i=0; i<n; i++)
        dp[i][0] = true;
    dp[0][v[0]] = true;

    for (int i=1; i<n; i++) {
        for(int j=1; j <= k; j++) {
            bool nt = dp[i-1][j];
            bool t = false;
            if (v[i] <= j)
                t = dp[i-1][j-v[i]];

            dp[i][j] = t || nt;
        }
    }

    int ts=0;
    for(int i=0; i<n; i++)
        ts += v[i];
    int ans = 1e9;
    for(int s1=0; s1<=ts/2; s1++)
        if(dp[n-1][s1])
            ans = min(ans,abs((ts-s1)-s1));

    return ans;
}

int knapsack(vector<int> wt,vector<int> val,int n, int maxw) {
    vector<vector<int>> dp(n,vector<int>(maxw+1,0));
    for(int i=wt[0]; i<maxw; i++)
        dp[0][i] = val[0];

    for(int i=1; i<n; i++) {
        for(int j=0; j<=maxw; j++) {
            int nt = dp[i-1][j];
            int t = INT_MIN;
            if(wt[i] <= j)
                t = val[i]+dp[i][j-wt[i]];
            
            dp[i][j] = max(t,nt);
        }
    }

    return dp[n-1][maxw];
}

int countPartitions(int n,int d,vector<int> v) {
    int ts = 0;
    for(int i=0; i<n; i++)
        ts += v[i];
    if(ts-d < 0 ||(ts-d)%2)
        return false;
    return countss(v,(ts-d)/2);
}

int targetSum(vector<int> v,int target) {        // assign signs
       return countPartitions(v.size(),target,v);
}

int main() {
    vector<int> arr = {2,1,2,3};
    cout << partionSSMinSumDiff(arr,3);
    return 0;
}
#include<iostream>
#include<vector>
#include<algorithm>
#include<climits>
using namespace std;

int coinChange(vector<int>& coins, int amount) {
    int n = coins.size();
    vector<vector<int>> dp(n,vector<int> (amount+1,0));

    for(int j=1; j<=amount; j++)
        if(j%coins[0] == 0)
            dp[0][j] = j/coins[0];

    for(int i=1; i<n; i++) {
        for(int j=1; j<=amount; j++) {
            int nt = dp[i-1][j];
            int t = 1e9;
            if(coins[i] <= j)
                t = 1+dp[i][j-coins[i]];
                
            dp[i][j] = min(nt,t);
        }
    }

    return dp[n-1][amount] >= 1e9 ? -1 : dp[n-1][amount];
}

int coinchange2(int amount, vector<int>& coins) {        // pick and no pick        
    int n = coins.size();        
    vector<vector<long long>> dp(n,vector<long long>(amount+1,0));        
    for(int j=0; j<=amount; j++)            
        dp[0][j] = (j%coins[0]==0);        
        
    for(int i=1; i<n; i++) {            
        for(int j=0; j<=amount; j++) {                
            long long nt = dp[i-1][j];                
            long long t = 0;                
            if(coins[i] <= j)                    
                t = dp[i][j-coins[i]];                
            dp[i][j] = nt+t;            
        }        
    }        
    return (int)dp[n-1][amount];    
}

int optimisedcc2(int amount, vector<int>& coins) {
    int n = coins.size();
    vector<vector<long long>> dp(n,
    vector<long long>(amount+1, 0));
    for(int j = 0; j <= amount; j++) 
        dp[0][j] = (j % coins[0] == 0);

    for(int i=1; i<n; i++) {
        for(int j=0; j<=amount; j++) {
            long long nt = dp[i-1][j];
            long long t = 0;
            if (coins[i] <= j)
                t = dp[i][j-coins[i]];

            dp[i][j] = t+nt;
        }
    }

    return dp[n-1][amount];
}

int UnboundedKnapsack(vector<int> wt,vector<int> val,int n, int maxw) {
    vector<vector<int>> dp(n,vector<int>(maxw+1,0));

    for(int j=wt[0]; j<=maxw; j++)
        dp[0][j] = (j/wt[0])*val[0];

    for(int i=1; i<n; i++) {
        for(int j=0; j<=maxw; j++) {
            int nt = dp[i-1][j];
            int t = INT_MAX;
            if(wt[i] <= j)
                t = val[i]+dp[i][j-wt[i]];
            dp[i][j] = min(t,nt);            
        }
    }

    return dp[n-1][maxw];
}

int rodcutting(int n,vector<int> v) {
    vector<vector<int>> dp(n, vector<int>(n+1,0));

    for(int j=0; j<=n; j++)
        dp[0][j] = j*v[0];

    for(int i=1; i<n; i++) {
        int rl = i+1;
        for(int j=0; j<=n; j++) {
            int nt=dp[i-1][j]; 
            int t=INT_MIN;
            if(rl <= j)    // i+1 = rod length
                t = v[i]+dp[i][j-rl];
            dp[i][j] = max(nt,t);
        }
    }

    return dp[n-1][n];
}

int main() {

    return 0;
}
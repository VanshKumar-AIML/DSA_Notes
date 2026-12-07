#include<iostream>
#include<vector>
#include<algorithm>
#include<climits>
using namespace std;

// Edit Distance :
int ed(string s, string t) {
    int n=s.length(), m=t.length();
    vector<vector<int>> dp(n+1, vector<int>(m+1));
    for(int i=0; i<=n; i++)
        dp[i][0] = i;
    for(int j=0; j<=m; j++)
        dp[0][j] = j;

    for(int i=1; i<=n; i++) {
        for(int j=1; j<=m; j++) {
            if(s[i-1] == t[i-1])
                dp[i][j] = dp[i-1][j-1];
            else
                dp[i][j] = min({1+dp[i-1][j],1+dp[i][j-1],1+dp[i-1][j-1]});
        }
    }

    return dp[n][m];
}

// Wildcard matching :
bool isMatch(string s, string p) {
    int n=s.length(), m=p.length();
    vector<vector<bool>> dp(n+1, vector<bool>(m+1,false));

    dp[0][0] = true;
    for(int j=1; j<=m; j++)
        if(p[j-1] == '*')
            dp[0][j] = dp[0][j-1];
    for(int i=1; i<=n; i++) 
        dp[i][0] = false;

    for(int i=1;  i<=n; i++) {
        for(int j=1; j<=m; j++) {
            if(s[i-1] == p[j-1] || p[j-1] == '?')
                dp[i][j] = dp[i-1][j-1];
            else if(p[j-1] == '*')
                dp[i][j] = dp[i-1][j] || dp[i][j-1];
            else
                dp[i][j] = false;
        }
    }

    return dp[n][m];
}

// DP on stocks :

int bs1(vector<int> p) {        // buy and sell stock
    int n = p.size();
    int m = p[0];
    int ans = 0;
    for(int i=0; i<n; i++) {
        int c = p[i]-m;
        ans = max(ans,c);
        m = min(m,p[i]);
    }
    return ans;
}

int bs2(vector<int> p) {        // 2 -> unlimited transactions
    int n = p.size();
    vector<vector<long>> dp(n+1, vector<long>(2,0));
    dp[n][0] = 0;
    dp[n][1] = 0;

    for(int i=n-1; i>=0; i++) 
        for(int j=0; j<=1; j++) {
            if(j) 
                dp[i][j] = max(-p[i]+dp[i+1][0],dp[i+1][1]);
            else
                dp[i][j] = max(p[i]+dp[i+1][1],dp[i+1][0]);
        }

    return dp[0][1];
}

int bs3(vector<int> p) {        // 3 -> with 2 max transactions numbers
    int n = p.size();
    vector<vector<vector<int>>> dp(n+1, vector<vector<int>>(2, vector<int>(3,0)));

    for(int i=n-1; i>=0; i--) {
        for(int j=0; j<=2; j++) {
            for(int cap=1; cap<=2; cap++) {
                if(j == 1)
                    dp[i][j][cap] = max(-p[i]+dp[i+1][0][cap], dp[i+1][1][cap]);
                else
                    dp[i][j][cap] = max(p[i]+dp[i+1][1][cap-1], dp[i+1][0][cap-1]);
            }
        }
    }

    return dp[0][1][2];
}

int bs4(vector<int> p,int k) {      // 4 -> atmost k transactions
    int n = p.size();
    vector<vector<int>> dp(n+1, vector<int>(k+1,0));
    for(int i=n-1; i>=0; i--) {
        for(int j=2*k-1; j>=0; j--) {
            if(j%2 == 0)
                dp[i][j] = max(-p[i]+dp[i+1][j+1],dp[i+1][j]);
            else
                dp[i][j] = max(p[i]+dp[i+1][j+1], dp[i+1][j]);
        }
    }
    return dp[0][0];
}


int bs5(vector<int> p) {            // 5 -> with cooldown 
    int n = p.size();
    vector<vector<int>> dp(n+2, vector<int>(2,0));
    for(int i=n-1; i>=0; i--) {
        for(int j=0; j<=1; j++) {
            if(j==1)        // buy
                dp[i][j] = max(-p[i]+dp[i+1][0], dp[i+1][1]);
            else            // sell
                dp[i][j] = max(p[i]+dp[i+2][1], dp[i+1][0]);
        }
    }

    return dp[0][1];
}

int bs6(vector<int> p,int fee) {            // 6 -> with fee
     int n = p.size();
    vector<vector<long>> dp(n+1, vector<long>(2,0));
    dp[n][0] = 0;
    dp[n][1] = 0;

    for(int i=n-1; i>=0; i++) {
        for(int j=0; j<=1; j++) {
            long ans = 0;
            if(j) 
                ans = max(-p[i]+dp[i+1][0],dp[i+1][1]);
            else
                ans = max(p[i]-fee+dp[i+1][1],dp[i+1][0]);      // while selling decrease fee

            dp[i][j] = ans;
        }
    }

    return dp[0][1];
}

// LIS by binary search :
int LIS(vector<int> v) {
    int n = v.size();
    vector<int> t;

    for(int i=0; i<n; i++) {
        int x = v[i];

        int l=0, h=t.size();
        while(l < h) {
            int m = l+(h-l)/2;
            if(t[m] >= x)
                h = m;
            else
                l = m+1;
        }

        if(l == t.size())
            t.push_back(x);
        else
            t[l] = x;
        
    }

    return t.size();
}

int main() {
    
    return 0;
}
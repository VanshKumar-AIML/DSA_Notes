#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;

int lcs(string s1,string s2) {
    int n = s1.length(), m = s2.length();
    vector<vector<int>> dp(n+1, vector<int>(m+1));
    for(int i=0; i<=n; i++)
        dp[i][0] = 0;
    for(int j=0; j<=m; j++)
        dp[0][j] = 0;

    for(int i=1; i<=n; i++) {
        for(int j=1; j<=m; j++) {
            if(s1[i-1] == s2[j-1])
                dp[i][j] = 1+dp[i-1][j-1];
            else
                dp[i][j] = max(dp[i-1][j],dp[i][j-1]);
        }
    }

    return dp[n][m];
}

string printlcs(string s1,string s2) {
    int n = s1.length(), m = s2.length();
    vector<vector<int>> dp(n+1,vector<int>(m+1));

    for(int i=0; i<=n; i++)
        dp[i][0] = 0;
    for(int j=0; j<=m; j++)
        dp[0][j] = 0;

    for(int i=1; i<=n; i++) {
        for(int j=1; j<=m; j++) {
            if(s1[i-1] == s2[j-1])
                dp[i][j] = 1+dp[i-1][j-1];
            else
                dp[i][j] = max(dp[i-1][j],dp[i][j-1]);
        }
    }

    // return dp[n][m];
    // printLCS :
    int l = dp[n][m];
    string ans = "";
    for(int i=0; i<l; i++)
        ans += '#';

    int idx = l-1;
    int i=n, j=m;
    while(i>0 && j>0) {
        if(s1[i-1] == s2[j-1]) {
            ans[idx] = s1[i-1];
            idx--;
            i--,j--;
        }
        else if(dp[i-1][j] > dp[i][j-1]) {
            ans[idx] = s1[i-1];
            idx--;
            i--;
        }
        else {
            ans[idx] = s2[j-1];
            j--;
        }
    }

    return ans;
}

int longestCS(string s1,string s2) {
    int n = s1.length(), m = s2.length();
    vector<vector<int>> dp(n+1, vector<int>(m+1));
    for(int i=0; i<=n; i++)
        dp[i][0] = 0;
    for(int j=0; j<=m; j++)
        dp[0][j] = 0;

    for(int i=1; i<=n; i++) {
        for(int j=1; j<=m; j++) {
            if(s1[i-1] == s2[j-1])
                dp[i][j] = 1+dp[i-1][j-1];
            else
                dp[i][j] = 0;
        }
    }

    return dp[n][m];
}

int LPS(string s) {     // longest palindromic substring
    string r = s;
    reverse(r.begin(),r.end());
    return lcs(s,r);
}

int minInsertionToLPS(string s) {
    return s.length()-LPS(s);
}

int minIND(string s1,string s2) {       // minimum insertion deletion to make s1->s2
    return s1.length()+s2.length()-2*lcs(s1,s2);
}

int printSCS(string s1,string s2) {     // Shortest common subsequence
    return s1.length()+s2.length()-lcs(s1,s2);
}

int ns(string s,string t) {         // Distinct subsequence
    int n=s.length(),m=t.length();
    vector<vector<int>> dp(n+1, vector<int>(m+1));      // int -> double => to prevent overflow
    for(int i=0; i<=n; i++)
        dp[i][0] = 1;
    for(int j=0; j<=m; j++)
        dp[0][j] = 0;

    for(int i=0; i<=n; i++) {
        for(int j=0; j<=m; j++) {
            if(s[i-1] == t[j-1])
                dp[i][j] = dp[i-1][j]+dp[i-1][j-1];
            else
                dp[i][j] = dp[i-1][j];
        }
    }

    return dp[n][m];        // (int)dp[n][m]
}

int main() {
    return 0;
}
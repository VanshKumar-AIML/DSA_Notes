#include<iostream>
#include<vector>
#include<climits>
#include<algorithm>
using namespace std;

vector<int> ds(vector<int> v) {     // Largest Divisible Subset
    int n = v.size();
    vector<int> dp(n,1), hash(n);
    int m=1, li=0;      // last index
    sort(v.begin(),v.end());

    for(int i=0; i<n; i++) {
        hash[i] = i;
        for(int j=0; j<i; j++) {
            if(v[i]%v[j] == 0 && 1+dp[i] < dp[j]) {
                dp[i] = 1+dp[j];
                hash[i] = j;
            }
        }
        if(dp[i] > m) {
            m = dp[i];
            li = i;
        }
    }

    vector<int> ans;
    ans.push_back(v[li]);
    while(hash[li] = li) {
        li = hash[li];
        ans.push_back(v[li]);
    }
    reverse(ans.begin(), ans.end());
    return ans;
}

bool comp(string s1,string s2) {        // comparator to sort string
    return s1.size() < s2.size();
}

bool cp(string& s1, string& s2) {       // condition in LIS which changes answer
    if(s1.size() != s2.size()+1)
        return false;
    
    int f=0, s=0;
    while(f < s1.size()) {
        if(s1[f] == s2[s]) {
            f++;
            s--;
        }
        else {
            f++;
        }
    }

    return (f == s1.size() && s == s2.size());
}

int lsc(vector<string> strs) {      // longest string chain
    int n = strs.size();
    sort(strs.begin(), strs.end(),comp);
    vector<int> dp(n,0);
    int m = 1;
    
    for(int i=0; i<n; i++) {
        for(int j=0; j<i; j++) {
            if(cp(strs[i],strs[j]) && 1+dp[j] > dp[i])
                dp[i] = 1+dp[j];
        }
        if(dp[i] > m)
            m = dp[i];
    }

    return m;
}

int lbs(vector<int> v) {        // longest Bitonic sequence
    int n = v.size();
    vector<int> dp1(n,1);
    for(int i=0 ;i<n; i++) 
        for(int j=0; j<i; j++) 
            if(v[i] < v[j] && 1+dp1[j] > dp1[i])
                dp1[i] = dp1[j]+1;

    vector<int> dp2(n,1);
    for(int i=n-1 ;i>=0; i--) 
        for(int j=n-1; j>=i; j--) 
            if(v[i] < v[j] && 1+dp2[j] > dp2[i])
                dp2[i] = dp2[j]+1;

    int m = 0;
    for(int i=0; i<n; i++)
        m = max(m, dp1[i]+dp2[i]-1);
    return m;
}

int countLIS(vector<int> v) {
    int n = v.size();
    vector<int> dp(n,1), cnt(n,1);
    int ml = 1;
    for(int i=1; i<n; i++) {
        for(int j=0; j<i; j++) {
            if(v[i] > v[j]) {
                if(1+dp[j] > dp[i]) {
                    dp[i] = 1+dp[j];
                    cnt[i] = cnt[j];
                }
                else if(dp[j]+1 == dp[i])
                    cnt[i] += cnt[j];
            }
        }
        ml = max(ml,dp[i]);
    }

    int ans=0;
    for(int i=0; i<n; i++)
        if(dp[i] == ml)
            ans += cnt[i];
    return ans;
}

int main() {
    
    return 0;
}
#include<iostream>
#include<vector>
#include<climits>
#include<algorithm>
using namespace std;

int fib(int x) {
    int a = 0, b = 1;
    for(int i=2; i<x; i++) {
        int c = a+b;
        a = b;
        b = c;
    }
    return b;
}

int cs(int n) {     // climbing stair
    if(n <= 2)
        return n;

    int p2 = 1, p1 = 2;
    for(int i=2; i<n; i++) {
        int c = p1+p2;
        p2 = p1;
        p1 = c;
    }

    return p1; 
}

int fg(vector<int>& v) {     // frog jump
    int n = v.size();
    int p1 = 0;
    int p2 = 0;
    for(int i=1; i<n; i++) {
        int l = p1+abs(v[i]-v[i-1]);
        int r = INT_MAX;
        if(i > 1)
            r = p2+abs(v[i]-v[i-2]);

        int c = min(l,r);
        p2 = p1;
        p1 = c;
    }
    return p1;
} 

int fg2(vector<int>& v,int k) {       
    int n = v.size();
    vector<int> dp(n,INT_MAX);
    dp[0] = 0;
    for(int i=1; i<n; i++)
        for(int j=1; j<n; j++) {
            if(i-j >= 0) {
                int jc = dp[i-j]+abs(v[i]-v[i-j]);
                dp[i] = min(dp[i],jc);
            }
            else
                break;
        }
    return dp[n-1];
}

int hr(vector<int> v) {
    int n = v.size();
    if(n == 0)
        return 0;
    if(n == 1)
        return v[0];
    
    int p2 = v[0];
    int p1 = max(v[0],v[1]);
    for(int i=2; i<n; i++) {
        int c = max(p1,p2+v[i]);
        p2 = p1;
        p1 = c;
    }
    return p1;
}

int hr2(vector<int> nums) {
    vector<int> ef(nums.begin()+1,nums.end());
    vector<int> el(nums.begin(),nums.end()-1);

    return max(hr(ef),hr(el));
}

int main() {
    vector<int> arr = {10,30,20,20};    // 30
    cout << hr2(arr);
    return 0;
}
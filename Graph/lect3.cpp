#include<iostream>
#include<vector>
#include<queue>
using namespace std;

// Alien dictionary :
string order(string dict[],int N,int k) {
    vector<vector<int>> adj(k);
    for(int i=0; i<N-1; i++) {
        string s1 = dict[i];
        string s2 = dict[i+1];
        int l = min(s1.length(),s2.length());
        for(int p=0; p<l; p++) {
            if(s1[p] != s2[p]) {
                adj[s1[p]-'a'].push_back(s2[p]-'a');
                break;
            }
        }
    }

    vector<int> ind(N,0);
    for(int i=0; i<k; i++)
        for(int ne:adj[i])
            ind[ne]++;

    queue<int> q;
    for(int i=0; i<k; i++)
        if(ind[i] == 0)
            q.push(i);

    string ans = "";
    while(!q.empty()) {
        int c = q.front();
        q.pop();
        ans += char(c + 'a');

        for(char ne:adj[c]) {
            ind[ne]--;
            if(ind[ne] == 0)
                q.push(ne);
        }
    }

    if(ans.length() != k)
        return "";
    return ans;
}

vector<vector<int>> FloydWarshell(vector<vector<int>> mat) {
    int n = mat.size();
    for(int k=0; k<n; k++) 
        for(int i=0; i<n; i++) 
            for(int j=0; j<n; j++) 
                if(mat[i][k] < 1e8 && mat[k][j] < 1e8) 
                    mat[i][j] = min(mat[i][j], mat[i][k]+mat[k][j]);
    
    return mat;
}

vector<int> dijistra(vector<pair<int,int>> adj,int src) {
    int n = adj.size();
    vector<int> d(n,1e8);
    d[src] = 0;

    priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>> q;
    q.push({0,src});

    while(!q.empty()) {
        int v = q.top().first;
        int u = q.top().second;
        q.pop();

        if(v>d[u])
            continue;

        for(auto& ed : adj) {
            int c = ed.first;
            int wt = ed.second;

            if(d[u]+wt < d[c]) {
                d[c] = d[u]+wt;
                q.push({d[c],c});
            }
        }
    }

    return d;
}

vector<int> bellmenFord(int n,vector<vector<int>> eds,int s) {
    vector<int> d(n,1e8);
    d[s] = 0;

    for(int i=0; i<n; i++) {
        for(int j=0; j<eds.size(); j++) {
            int u = eds[j][0];
            int v = eds[j][1];
            int wt = eds[j][0];

            if(d[u]<1e8 && d[u]+wt<d[v])
                d[v] = d[u]+wt;
        }
    }

    // check negative edges :
    for(int i=0; i<eds.size(); i++) {
        int u = eds[i][0];
        int v = eds[i][1];
        int wt = eds[i][2];

        if(d[u] < 1e8 && d[u]+wt<d[v])
            return {-1};
    }

    return d;
}

int main() {
    string d[] = {"baa","abcd","abca","cab","cad"};
    cout << order(d,5,4);    
    return 0;
}
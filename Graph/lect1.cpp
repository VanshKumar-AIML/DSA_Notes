#include<iostream>
#include<vector>
#include<queue>
using namespace std;

void bfs(vector<vector<int>> adj, int n) {
    int st = 1;
    queue<int> q;
    q.push(st);
    vector<bool> v(n+1,false);     // visited
    v[st] = true;

    while(!q.empty()) {
        int c = q.front();
        q.pop();

        cout << c << " ";
        for(int ne: adj[c]) {
            if(!v[ne]) {
                v[ne] = true;
                q.push(ne);
            }
        }
    } 
}

void dfsh(vector<bool>& v,vector<vector<int>>& adj,int st,int p) {
    cout << st << " ";
    for(int ne: adj[st]) {
        if(!v[ne]) {
            v[ne] = true;
            dfsh(v,adj,ne,st);
        }
    }
}

void dfs(vector<vector<int>> adj, int n) {
    vector<bool> v(n+1,false);
    int st = 1;
    v[st] = true;
    dfsh(v,adj,st,-1);
}

bool undirected_dc(vector<vector<int>>& adj,int n) {
    vector<bool> v(n+1,false);

    for(int i=1; i<=n; i++) {
        if(!v[i]) {
            queue<pair<int,int>> q;
            q.push({i,-1});
            v[i] = true;

            while(!q.empty()) {
                int c = q.front().first;
                int p = q.front().second;
                q.pop();

                for(int ne: adj[c]) {
                    if(!v[ne]) {
                        v[ne] = true;
                        q.push({ne,c});
                    }
                    else if(ne != p)
                        return true;
                }
            }
        }
    }

    return false;
}

bool directed_dc(vector<vector<int>>& adj,int n) {
    vector<int> ind(n+1,0);     // indegree

    for(int i=1; i<=n; i++) 
        for(int ne: adj[i])
            ind[ne]++;

    queue<int> q;
    for(int i=1; i<=n; i++) 
        if(ind[i] == 0) 
            q.push(i);

    int cnt = 0;
    while(!q.empty()) {
        int c = q.front();
        q.pop();
        cnt++;

        for(int ne : adj[c]) {
            ind[ne]--;
            if(ind[ne] == 0)
                q.push(ne);
        }
    }    

    return cnt != n;
}

int main() {
    /*
    int n;          // undirected graph
    cin >> n;
    vector<vector<int>> adj(n+1);
    for(int i=0; i<n-1; i++) {
        int u,v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    */
    int n;          // directed graph
    cin >> n;
    vector<vector<int>> adj(n+1);
    for(int i=0; i<n-1; i++) {
        int u,v;
        cin >> u >> v;
        adj[u].push_back(v);
    }
    

    return 0;
}
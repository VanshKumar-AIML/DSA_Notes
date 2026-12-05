#include<iostream>
#include<vector>
using namespace std;

// Tarjan Algorithm : -> critical connections : O(V+2E+3N)
int timer0 = 0;
void dfs(int cn, int par,vector<bool> &v,vector<vector<int>> &adj,int tin[], int low[],vector<vector<int>> &b) {

    v[cn] = true;
    tin[cn] = low[cn] = timer0++;

    for(int it : adj[cn]) {
        if(it == par) continue;

        if(!v[it]) {
            dfs(it, cn, v, adj, tin, low, b);
            low[cn] = min(low[cn], low[it]);

            // Bridge condition
            if(low[it] > tin[cn])
                b.push_back({cn, it});
        }
        else {
            low[cn] = min(low[cn], tin[it]);
        }
    }
}

vector<vector<int>> f(int n, vector<vector<int>> &connections) {
    vector<vector<int>> adj(n);
    for(auto &it : connections) {
        adj[it[0]].push_back(it[1]);
        adj[it[1]].push_back(it[0]);
    }

    vector<bool> v(n, false);
    int tin[n], low[n];

    for(int i = 0; i < n; i++) {
        tin[i] = -1;
        low[i] = -1;
    }

    vector<vector<int>> b;   // bridges

    for(int i = 0; i < n; i++)
        if(!v[i])
            dfs(i, -1, v, adj, tin, low, b);

    return b;
}

// Articulation points :
int timer = 0;
void dfs(int cn, int par,vector<bool> &v,int low[], int tin[],vector<bool> &mark,vector<vector<int>> &adj) {
    v[cn] = true;
    tin[cn] = low[cn] = timer++;
    int c = 0;

    for(int it : adj[cn]) {
        if(it == par) continue;

        if(!v[it]) {
            dfs(it, cn, v, low, tin, mark, adj);
            low[cn] = min(low[cn], low[it]);

            if(low[it] >= tin[cn] && par != -1)
                mark[cn] = true;

            c++;
        }
        else {
            low[cn] = min(low[cn], tin[it]);
        }
    }

    if(par == -1 && c > 1)
        mark[cn] = true;
}

vector<int> ar(int n, vector<vector<int>> &adj) {
    vector<bool> v(n, false), mark(n, false);

    int tin[n], low[n];
    for(int i = 0; i < n; i++) {
        tin[i] = -1;
        low[i] = -1;
    }

    for(int i = 0; i < n; i++)
        if(!v[i])
            dfs(i, -1, v, low, tin, mark, adj);

    vector<int> ans;
    for(int i = 0; i < n; i++)
        if(mark[i])
            ans.push_back(i);

    if(ans.empty())
        return {-1};
    return ans;
}

int main() {
    int n, m;
    cin >> n >> m;

    vector<vector<int>> adj(n);
    for(int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    timer = 0;
    vector<int> ans = ar(n, adj);
    cout << "------------------------------\n";
    for(int x : ans)
        cout << x << " ";

    return 0;
}
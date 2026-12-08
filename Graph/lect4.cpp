#include<iostream>
#include<queue>
#include<vector>
#include<algorithm>
#include<stack>
using namespace std;

// Prim Algorithm:
int prim(vector<pair<int,int>> adj,int n) {
    vector<bool> v(n,false);
    priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>> q;
    q.push({0,0});
    int ans = 0;

    while(!q.empty()) {
        int c = q.top().first;
        int wt = q.top().second;
        q.pop();

        if(v[c])
            continue;

        ans += wt;
        v[c] = true;

        for(auto& it: adj) {
            int nd = it.first;
            int nw = it.second;

            if(!v[nd]) {
                v[nd] = true;
                q.push({nd,nw});
            }
        }
    }

    return ans;
}

class Disjoint_set {
public:
    vector<int> rank, par, size;
public:
    Disjoint_set(int n) {
        rank.resize(n+1,0);
        size.resize(n+1,1);
        par.resize(n+1);
        for(int i=0; i<=n; i++)
            par[i] = i;
    }

    int findpar(int node) {
        if(node == par[node])
            return -1;
        return par[node] = findpar(par[node]);
    }

    void unionbyRank(int n1,int n2) {
        int p1 = findpar(n1);
        int p2 = findpar(n2);

        if(p1 == p2)
            return ;

        if(rank[p1] < rank[p2])
            par[p1] = p2;
        else if(rank[p1] > rank[p2])
            par[p2] = p1;
        else
            rank[p1]++;
    }

    void unionbySize(int n1,int n2) {
        int p1 = findpar(n1);
        int p2 = findpar(n2);

        if(p1 == p2)
            return ;
        
        if(size[p1] < size[p2]) {
            par[p1] = p2;
            size[p2] += size[p1];
        }
        else {
            par[p2] = p1;
            size[p1] += size[p2];
        }
    }
};

// Krushkal Algorithm :
int mst(int n,vector<vector<int>> adj) {
    vector<pair<int,pair<int,int>>> e;
    for(int i=0; i<n; i++) {
        for(auto it : adj) {
            int an = it[0];
            int wt = it[1];
            int node = it[2];

            e.push_back({wt,{node,an}});
        }
    }

    Disjoint_set d(n);
    sort(e.begin(),e.end());
    int ans = 0;

    for(auto it: e) {
        int wt = it.first;
        int u = it.second.first;
        int v = it.second.second;

        if(d.findpar(u) != d.findpar(v)) {
            ans += wt;
            d.unionbyRank(u,v);
        }
    }

    return ans;
}

// Kosaraju Algorithm : -> Strongly connected components
void dfs1(int node,vector<bool> v,vector<vector<int>> adj,stack<int> st) {
    v[node] = true;
    for(auto it:adj[node])
        if(!v[it])
            dfs1(it,v,adj,st);

    st.push(node);
}

void dfs2(int node,vector<bool> v,vector<vector<int>> adjT) {
    v[node] = true;
    for(auto it : adjT[node]) 
        if(!v[it])
            dfs2(it,v,adjT);
}

int kos(int n,vector<vector<int>> adj) {
    vector<bool> v(n,false);
    stack<int> st;
    for(int i=0; i<n; i++) 
        if(!v[i])
            dfs1(i,v,adj,st);
    
    vector<vector<int>> adjT(n);
    for(int i=0; i<n; i++) {
        v[i] = false;
        for(auto it:adj[i])
            adjT[it].push_back(i);
    }

    int scc = 0;
    while(!st.empty()) {
        int node = st.top();
        st.pop();
        if(!v[node]) {
            scc++;
            dfs2(node,v,adjT);
        }
    }

    return scc;
}

int main() {
    
    return 0;
}
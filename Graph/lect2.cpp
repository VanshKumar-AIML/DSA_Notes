#include<iostream>
#include<vector>
#include<queue>
#include<set>
using namespace std;

// Celebrity Problem :
int celeb(vector<vector<int>> mat) {
    int n = mat.size();
    int m = mat[0].size();

    vector<int> ind(m,0);
    vector<int> outd(n,0);
    for(int i=0; i<n; i++) {
        for(int j=0; j<m; j++) {
            if(i!=j && mat[i][j] == 1) {
                outd[i]++;
                ind[j]++;
            }
        }
    }

    for(int i=0; i<n; i++)
        if(ind[i]==n-1 && outd[i] == 0)
            return i;
    
    return -1;
}

// Rotten Oranges
int ro(vector<vector<int>> grid) {
    int n = grid.size();
    queue<pair<pair<int,int>,int>> q;
    vector<vector<int>> v(n,vector<int>(n,0));

    for(int i=0; i<n; i++) {
        for(int j=0; j<n; j++) {
            if(grid[i][j] == 2) {
                q.push({{i,j},0});
                v[i][j] = 2;
            }
        }
    }

    int tm = 0;
    vector<int> x = {-1,0,1,0};
    vector<int> y = {0,1,0,-1};

    while(!q.empty()) {
        int r = q.front().first.first;
        int c = q.front().first.second;
        int t = q.front().second;
        q.pop();

        tm = max(tm,t);
        for(int i=0; i<4; i++) {
            int nr = r+x[i];
            int nc = c+y[i];

            if(nr>=0 && nr<n && nc>=0 && nc<n && v[nr][nc]!=2 && grid[nr][nc]==1) {
                q.push({{nr,nc},t+1});
                v[nr][nc] = 2;
            }
        }
    }

    for(int i=0; i<n; i++)
        for(int j=0; j<n; j++)
            if(grid[i][j] == 1 && v[i][j] != 2)
                return -1;

    return tm;
}

// Number of distinct islands:
void dfs(int r,int c,vector<vector<int>>& grid,vector<vector<bool>>& v,
    vector<pair<int,int>>& l,int r0,int c0) {
    v[r][c] = true;
    l.push_back({r-r0,c-c0});

    vector<int> x = {-1,0,1,0};
    vector<int> y = {0,-1,0,1};

    for(int i=0; i<4; i++) {
        int nr = r+x[i];
        int nc = c+y[i];
        if(nr>=0 && nr<grid.size() && nc>=0 && nc<grid[0].size() && !v[nr][nc] && grid[nr][nc]==1) {
            dfs(nr,nc,grid,v,l,r0,c0);
        }
    }
}

int ndi(vector<vector<int>> grid) {
    int n = grid.size();
    int m = grid[0].size();
    vector<vector<bool>> v(n, vector<bool>(m,false));
    set<vector<pair<int,int>>> st; 
    for(int i=0; i<n; i++) {
        for(int j=0; j<m; j++) {
            if(!v[i][j] && grid[i][j] == 1) {
                vector<pair<int,int>> l;
                dfs(i,j,grid,v,l,i,j);
                st.insert(l);
            }
        }
    }

    return st.size();
}

bool isBipartite(vector<vector<int>>& adj,int n) {
    vector<int> color(n+1,-1);

    for(int i=1; i<=n; i++) {
        if(color[i] != -1)
            continue;
        
        queue<int> q;
        q.push(i);
        color[i] = 0;

        while(!q.empty()) {
            int c = q.front();
            q.pop();

            for(int ne:adj[c]) {
                if(color[ne] == -1) {
                    color[ne] = 1 - color[c];
                    q.push(ne);
                }
                else if(color[ne] == color[c])
                    return false;
            }
        }
    }

    return true;
}

// Kahn Algorithm :
bool Couse_Schedule(vector<vector<int>>& adj,int n) {
    vector<int> ind(n+1,0);     // indegree

    for(int i=1; i<=n; i++) 
        for(int ne: adj[i])
            ind[ne]++;

    queue<int> q;
    for(int i=1; i<=n; i++) 
        if(ind[i] == 0) 
            q.push(i);

    vector<int> order;
    while(!q.empty()) {
        int c = q.front();
        q.pop();
        order.push_back(c);

        for(int ne : adj[c]) {
            ind[ne]--;
            if(ind[ne] == 0)
                q.push(ne);
        }
    }    

    return (order.size() != n);     // if(order.size() != n)    return {};
}                                   // return order; -> CS2 

int main() {
    int n;
    cin >> n;
    vector<vector<int>> adj(n+1);
    for(int i=0; i<n-1; i++) {
        int u,v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    cout << isBipartite(adj,n);
    return 0;
}
#include<iostream>
#include<queue>
#include<map>
#include<unordered_map>
#include<unordered_set>
using namespace std;

class TreeNode {
public:
    int val;
    TreeNode *left, *right;
public:
    TreeNode(int v) {
        val = v;
        left = nullptr;
        right = nullptr;
    }
    TreeNode(int v,TreeNode* r,TreeNode* l) {
        val = v;
        r = right;
        l = left;
    }
};

void bp(TreeNode* n,TreeNode* &t,int st,unordered_map<TreeNode*, TreeNode*>& p) {
    queue<TreeNode*> q;
    q.push(n);
    while(!q.empty()) {
        TreeNode* c = q.front();
        q.pop();
        if(c->val == st)
            t = c;

        if(c->left) {
            p[c->left] = c;
            q.push(c->left);
        }
        if(c->right) {
            p[c->right] = c;
            q.push(c->right);
        }
    }
}

int bt(unordered_map<TreeNode*,TreeNode*>& p,TreeNode* t) {
    unordered_set<TreeNode*> s;
    queue<TreeNode*> q;
    s.insert(t);
    q.push(t);

    int ans = -1;
    while(!q.empty()) {
        int sz = q.size();
        ans++;
        while(sz--) {
            TreeNode* n = q.front();
            q.pop();

            if(n->left && !s.count(n->left)) {
                q.push(n->left);
                s.insert(n->left);
            }
            if(n->right && !s.count(n->right)) {
                q.push(n->right);
                s.insert(n->right);
            }
            if(p.count(n) && !s.count(p[n])) {
                q.push(p[n]);
                s.insert(p[n]);
            }
        }
    }

    return ans;
}

void zigzag(vector<vector<int>>& v,TreeNode* n) {
    queue<TreeNode*> q;
    q.push(n);
    while(!q.empty()) {
        int s = q.size();
        vector<int> l(s);
        bool b = true;
        for(int i=0; i<s; i++) {
            TreeNode* c = q.front();
            q.pop();

            int idx = (b) ? i : s-i-1;
            l[idx] = c->val;

            if(c->left)
                q.push(c->left);
            if(c->right)
                q.push(c->right);
        }
        v.push_back(l);
        b = !b;
    }
}

vector<int> lv(TreeNode* root) {
    vector<int> ans;
    queue<TreeNode*> q;
    q.push(root);

    while(!q.empty()) {
        int s = q.size();
        for(int i=0; i<s; i++) {
            TreeNode* n = q.front();
            q.pop();

            if(i == 0)              // i == s-1  -> right view
                ans.push_back(n->val);

            if(n->left)
                q.push(n->left);
            if(n->right)
                q.push(n->right);
        }        
    }

    return ans;
}

vector<int> tv(TreeNode* root) {        // top view
    vector<int> ans;
    if(!root)
        return ans;
    
    map<int,int> tm;
    queue<pair<TreeNode*,int>> q;
    q.push({root,0});

    while(!q.empty()) {
        TreeNode* c = q.front().first;
        int t = q.front().second;

        if(tm.find(t) == tm.end())      // tm[t] = c->val;  -> bottom
            tm[t] = c->val;

        if(c->left)
            q.push({c->left,t-1});
        if(c->right)
            q.push({c->right,t+1});
    }

    for(auto x:tm)
        ans.push_back(x.second);
    return ans;
}

int main() {
    /*
    TreeNode* n = new TreeNode(5);
    n->left = new TreeNode(3);
    n->right = new TreeNode(6);
    n->left->left = new TreeNode(2);
    n->left->right = new TreeNode(4);

    
    TreeNode* t = nullptr;
    unordered_map<TreeNode*, TreeNode*> p;
    int st = 4;
    bp(n,t,st,p);
    cout << bt(p,t);

    vector<vector<int>> v;
    zigzag(v,n);
    */
    
    return 0;
}
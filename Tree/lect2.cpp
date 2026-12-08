#include<iostream>
#include<stack>
#include<vector>
using namespace std;

class Node{
public:
    int val;
    Node* left, *right;
public:
    Node(int v) {
        val = v;
        left = nullptr;
        right = nullptr;
    }
};

class I{
    stack<Node*> st;
    void pushleft(Node* r) {
        while(r) {
            st.push(r);
            r = r->left;
        }
    }

public:
    I(Node* root) {
        pushleft(root);
    }
    int next() {
        Node* n = st.top();
        st.pop();
        pushleft(n->right);
        return n->val;
    }
    bool hasNext() {
        return !st.empty();
    }
};

int solve(Node* root,int x) {
    int ans = -1;
    while(root) {
        if(root->val == x)
            return x;
        if(root->val < x) {         // root->val > x -> ceil of BST
            ans = root->val;
            root = root->right;     // root = root->left
        }
        else
            root = root->left;      // root = root->right
    }
    return ans;
}

void inorder(Node* root, vector<int>& v) {
    if(!root)
        return ;
                                // postorder                   preorder
    root->left;                 // root->left                  v.push_back(root->val);
    v.push_back(root->val);     // root->right                 root->left
    root->right;                // v.push_back(root->val)      root->right
}

int main() {
    return 0;
}
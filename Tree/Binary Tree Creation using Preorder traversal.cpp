#include <iostream>
#include <vector>
#include <queue>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;

public:
    Node(int val) {
        data = val;
        left = right = nullptr;
    }
};

int idx = -1;

Node* buildTree(vector<int>& tree) {
    idx++;
    
    if (idx == tree.size() || tree[idx] == -1) return nullptr;
    
    Node* root = new Node(tree[idx]);
    
    root->left = buildTree(tree);
    root->right = buildTree(tree);
    
    return root;
}

void preorder(Node*& root) {
    if (!root) return;
    
    cout << root->data << " ";
    preorder(root->left);
    preorder(root->right);
}

void inorder(Node*& root) {
    if (!root) return;
    
    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

void postorder(Node*& root) {
    if (!root) return;
    
    postorder(root->left);
    postorder(root->right);
    cout << root->data << " ";
}

void levelorder(Node*& root) {
    if (!root) return;
    
    queue<Node*> q;
    q.push(root);
    
    while(!q.empty()) {
        Node* curr = q.front();
        q.pop();
        
        cout << curr->data << " ";
        
        if (curr->left) q.push(curr->left);
        if (curr->right) q.push(curr->right);
    }
}

int main() {
	// Preorder traversal with -1 null markers
    vector<int> tree = {3, 2, 1, -1, -1, -1, 5, 4, -1, -1, 6, -1, -1};
    
    Node* root = buildTree(tree);
    
    cout << "\nPreorder: ";
    preorder(root);
    
    cout << "\nInorder: ";
    inorder(root);
    
    cout << "\nPostorder: ";
    postorder(root);
    
    cout << "\nLevel order: ";
    levelorder(root);

    return 0;
}
#include <iostream>
#include <vector>
#include <queue>
#include <climits>
using namespace std;

struct Node{
    Node* left;
    Node* right;
    int data;

public:
    Node(int val) {
        data = val;
        left = right = nullptr;
    }
};

Node* insertNode(Node* &root, int val) {
    if (!root) return new Node(val);
    
    if (val < root->data) 
        root->left = insertNode(root->left, val);
    
    else if (val > root->data) 
        root->right = insertNode(root->right, val);
    
    return root;
}


Node* sortedToBST(vector<int>& arr, int left, int right) {
    if (left > right) return nullptr;

    int mid = left + (right - left) / 2;

    Node* root = new Node(arr[mid]);

    root->left = sortedToBST(arr, left, mid - 1);
    root->right = sortedToBST(arr, mid + 1, right);

    return root;
}

void inorderSort(Node* root, vector<int>& arr) {
    if (!root) return;
    
    inorderSort(root->left, arr);
    arr.push_back(root->data);
    inorderSort(root->right, arr);
}

Node* mergeBST (Node* root1, Node* root2) {
    vector<int> arr1, arr2;

    inorderSort(root1, arr1);
    inorderSort(root2, arr2);
    
    vector<int> temp;
    
    int i = 0, j = 0;
    
    while (i < arr1.size() && j < arr2.size()) {
        if (arr1[i] < arr2[j]) 
            temp.push_back(arr1[i++]);
        
        else
            temp.push_back(arr2[j++]);
    }
    
    while (i < arr1.size()) temp.push_back(arr1[i++]);
    while (j < arr2.size()) temp.push_back(arr2[j++]);
    
    return sortedToBST(temp, 0, temp.size() - 1);
}

void preorder(Node* &root) {
    if (!root) return;
    
    cout << root->data << " ";
    preorder(root->left);
    preorder(root->right);
}

void inorder(Node* &root) {
    if (!root) return;
    
    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

void postorder(Node* &root) {
    if (!root) return;
    
    postorder(root->left);
    postorder(root->right);
    cout << root->data << " ";
}

void levelorder(Node* &root) {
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
    vector<int> tree1 = {8, 2, 10, 1};
    vector<int> tree2 = {5, 3, 0};
    
    Node* root1 = nullptr;
    
    for (const auto& x : tree1)
        root1 = insertNode(root1, x);
    
    Node* root2 = nullptr;
    for (const auto& x : tree2)
        root2 = insertNode(root2, x);
    
    cout << "\nPreorder: ";
    preorder(root1);
    
    cout << "\nInorder: ";
    inorder(root1);
    
    cout << "\nPostorder: ";
    postorder(root1);
    
    cout << "\nLevel order: ";
    levelorder(root1);
    
    
    cout << "\nPreorder: ";
    preorder(root2);
    
    cout << "\nInorder: ";
    inorder(root2);
    
    cout << "\nPostorder: ";
    postorder(root2);
    
    cout << "\nLevel order: ";
    levelorder(root2);
    
    
    cout << "\nMerge two BSTs: ";
    Node* newRoot = mergeBST(root1, root2);
    
    cout << "\nPreorder: ";
    preorder(newRoot);
    
    cout << "\nInorder: ";
    inorder(newRoot);
    
    cout << "\nPostorder: ";
    postorder(newRoot);
    
    cout << "\nLevel order: ";
    levelorder(newRoot);
    

    return 0;
}
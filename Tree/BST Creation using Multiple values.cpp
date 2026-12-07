#include <iostream>
#include <vector>
#include <queue>
#include <climits>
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

Node* insertNode (Node* root, int val) {
    if (!root) return new Node(val);

    if (val < root->data) 
        root->left = insertNode (root->left, val);
    
    else if (val > root->data)
        root->right = insertNode (root->right, val);

    return root;
}


bool searchNode (Node*& root, int key) {
    if (!root) return false;
    
    if (root->data == key) return true;
    
    else if (key < root->data) 
        return searchNode(root->left, key);
    else
        return searchNode(root->right, key);
}

Node* deleteNode (Node*& root, int key) {
	if (!root) return nullptr;

	// Search for the node
	if (key < root->data)
		root->left = deleteNode (root->left, key);

	else if (key > root->data)
		root->right = deleteNode (root->right, key);

	else {
		// Node found

		// Case 1: No child
		if (!root->left && !root->right) {
			delete root;
			return nullptr;
		}

		// Case 2: One child
		else if (!root->left) {
			Node* temp = root->right;
			delete root;
			return temp;
		}
		else if (!root->right) {
			Node* temp = root->left;
			delete root;
			return temp;
		}

		// Case 3: Two children
		else {
			// Find inorder successor (min in right subtree)
			Node* succ = root->right;
			while (succ->left) {
				succ = succ->left;
			}

			// Copy successor's value
			root->data = succ->data;

			// Delete successor node
			root->right = deleteNode (root->right, succ->data);
		}
	}

	return root;
}

bool helper (Node* root, long long minVal, long long maxVal) {
    if (!root) return true;
    
    if (root->data <= minVal || root->data >= maxVal) return false;
    
    return helper(root->left, minVal, root->data) &&
           helper(root->right, root->data, maxVal);
}

bool isValidBST(Node* root) {
	return helper(root, LLONG_MIN, LLONG_MAX);
}

Node* prevNode = nullptr;
int minDistance(Node* root) {
    if (!root) return INT_MAX;
    
    int ans = INT_MAX;
    
    if (root->left) {
        int leftMin = minDistance(root->left);
        ans = min (ans, leftMin);
    }
    
    if (prevNode != nullptr) {
        ans = min (ans, root->data - prevNode->data);
    }
    
    prevNode = root;
    
    if (root->right) {
        int leftMax = minDistance(root->right);
        ans = min (ans, leftMax);
    }
    
    return ans;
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
    vector<int> tree = {4, 8, 1, 6, 3, 5};
    
    Node* root = nullptr;
    
    for (const auto& val : tree)
        root = insertNode(root, val);
    
    cout << "\nPreorder: ";
    preorder(root);
    
    cout << "\nInorder: ";
    inorder(root);
    
    cout << "\nPostorder: ";
    postorder(root);
    
    cout << "\nLevel order: ";
    levelorder(root);
    
    cout << "\nIs Valid BST: " << isValidBST(root);
    cout << "\nMinimum distance b/w two nodes: " << minDistance(root);


    return 0;
}
bool searchNode(Node* root, int key) {
    if (!root) return false;
    
    if (root->data == key) return true;
    
    else if (key < root->data) 
        return searchNode(root->left, key);
    else
        return searchNode(root->right, key);
}

/*

Time Complexity: Inserting = Searching = Deleting = O(log N)

If BST is skewed, complexity began O(N).

*/
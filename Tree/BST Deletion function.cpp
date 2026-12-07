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

/*

Standard BST Deletion:
	Case 1: Node has NO children (Leaf node)
		Just delete it and return NULL.

	Case 2: Node has ONE child
		Replace node with its only child (80).

	Case 3: Node has TWO children (MOST IMPORTANT)
		Replace node’s value with:
			Inorder Successor (smallest value in right subtree)
					OR
			Inorder Predecessor (largest in left subtree)
		Most implementations use inorder successor.
		Then:
			Delete that successor node recursively
*/
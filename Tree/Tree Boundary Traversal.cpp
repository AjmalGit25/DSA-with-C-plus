bool isLeaf(Node *root) {
	return root->left == nullptr && root->right == nullptr;
}

void leftBoundary(Node *root, vector<int>& ans) {
	Node* curr = root->left;

	while(curr) {
		if (!isLeaf(curr))
			ans.push_back(curr->data);

		if (curr->left)
			curr = curr->left;

		else
			curr = curr->right;
	}
}

void leaves(Node *root, vector<int>& ans) {
	if (!root) return;

	if (isLeaf(root)) {
		ans.push_back(root->data);
		return;
	}

	leaves(root->left, ans);
	leaves(root->right, ans);
}

void rightBoundary(Node *root, vector<int>& ans) {
	Node* curr = root->right;

	vector<int> temp;

	while(curr) {
		if (!isLeaf(curr))
			temp.push_back(curr->data);

		if (curr->right)
			curr = curr->right;

		else
			curr = curr->left;
	}

	for (int i = temp.size() - 1; i >= 0; i--)
		ans.push_back(temp[i]);
}


vector<int> boundaryTraversal(Node *root) {
	vector<int> ans;

	if (!root) return ans;

	if (!isLeaf(root))
		ans.push_back(root->data);

	leftBoundary(root, ans);
	leaves(root, ans);
	rightBoundary(root, ans);

	return ans;
}

/*

Boundary traversal:
	1. Root node (only once).
	2. Left boundary (excluding leaf nodes).
	3. Leaf nodes (from left to right).
	4. Right boundary (excluding leaf nodes, in reverse order).



Time: O(n)
Space: O(n)

*/
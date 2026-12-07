
vector<int> inorderTraversal (TreeNode* root) {
	vector<int> ans;
	TreeNode* curr = root;

	while (curr) {
		if (!curr->left) {
			ans.push_back(curr->val);
			curr = curr->right;
		}
		else {
			TreeNode* predecessor = curr->left;

			while (predecessor->right &&
			        predecessor->right != curr) {
				predecessor = predecessor->right;
			}

			if (!predecessor->right) {
				predecessor->right = curr;
				curr = curr->left;
			}
			else {
				predecessor->right = nullptr;
				ans.push_back(curr->val);
				curr = curr->right;
			}
		}
	}

	return ans;
}

/*

Morris Inorder Traversal = Inorder Traversal without recursion and without using a stack.

*/
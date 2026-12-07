void mirror(Node* root) {
	if (!root) return;

	swap(root->left, root->right);

	mirror(root->left);
	mirror(root->right);
}

/*

Mirror of a Binary Tree = Invert a Binary Tree

Idea: Swap the left and right child of every node in the binary tree.



Time: O(n)
Space: O(h)


*/
int maxSum(Node *root, int& res) {
	if (!root)
		return 0;

	int left = max(0, maxSum(root->left, res));
	int right = max(0, maxSum(root->right, res));

	res = max(res, left + right + root->data);

	return root->data + max(left, right);
}

int findMaxSum(Node *root) {
	int res = root->data;

	maxSum(root, res);

	return res;
}

/*




*/
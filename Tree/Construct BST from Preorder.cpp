
TreeNode* build (vector<int>& preorder, int& i, long long bound) {
    if (i == preorder.size() || preorder[i] > bound)
        return nullptr;

    TreeNode* root = new TreeNode(preorder[i++]);

    root->left = build (preorder, i, root->val);
    root->right = build (preorder, i, bound);

    return root;
}

TreeNode* bstFromPreorder(vector<int>& preorder) {
    int i = 0;
    return build (preorder, i, LLONG_MAX);
}

/*


Preorder + Upper Bound

Time: O(n)

*/

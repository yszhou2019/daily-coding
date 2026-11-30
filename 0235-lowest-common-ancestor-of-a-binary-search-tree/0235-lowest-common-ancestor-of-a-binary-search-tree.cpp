/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode(int x) : val(x), left(NULL), right(NULL) {}
 * };
 */

class Solution {
public:
    TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
        int a = p->val;
        int b = q->val;
        if (b < a)
            swap(a, b);
        return dfs(root, a, b);
    }

    TreeNode* dfs(TreeNode* root, int a, int b) {
        if (root == nullptr)
            return nullptr;
        int val = root->val;
        if (val < a)
            return dfs(root->right, a, b);
        if (val > b)
            return dfs(root->left, a, b);
        return root;
    }
};
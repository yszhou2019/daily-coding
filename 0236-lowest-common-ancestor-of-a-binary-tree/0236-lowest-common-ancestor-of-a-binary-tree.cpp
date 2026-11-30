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
    TreeNode* res{nullptr};
    TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
        dfs(root, p, q);
        return res;
    }

    // return value: number of target nodes existing in root and its subtrees
    int dfs(TreeNode* root, TreeNode* p, TreeNode* q) {
        if (root == nullptr)
            return 0;
        int cnt = dfs(root->left, p, q) + dfs(root->right, p, q);
        if (root == p || root == q)
            cnt++;
        if (cnt == 2 && res == nullptr)
            res = root;
        return cnt;
    }
};
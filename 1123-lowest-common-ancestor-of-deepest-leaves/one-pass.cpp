/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left),
 * right(right) {}
 * };
 */
class Solution {
public:
    struct Info {
        int depth;
        TreeNode* node;
    };

    TreeNode* lcaDeepestLeaves(TreeNode* root) { return dfs(root).node; }

    Info dfs(TreeNode* node) {
        if (node == nullptr)
            return {0, nullptr};
        auto l = dfs(node->left);
        auto r = dfs(node->right);
        if (l.depth == r.depth)
            return {l.depth + 1, node};
        if (l.depth > r.depth)
            return {l.depth + 1, l.node};
        return {r.depth + 1, r.node};
    }
};
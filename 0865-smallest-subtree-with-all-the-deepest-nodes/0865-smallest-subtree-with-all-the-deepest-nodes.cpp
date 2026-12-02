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
    using PIP = pair<int, TreeNode*>;
    TreeNode* subtreeWithAllDeepest(TreeNode* root) { return dfs(root).second; }

    PIP dfs(TreeNode* node) {
        if (node == nullptr)
            return {0, nullptr};
        auto l = dfs(node->left);
        auto r = dfs(node->right);
        if (l.first == r.first)
            return {l.first + 1, node};
        if (l.first > r.first)
            return {l.first + 1, l.second};
        return {r.first + 1, r.second};
    }
};
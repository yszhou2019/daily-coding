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
    array<int, 1010> count;
    int maxDepth;
    TreeNode* res;
    TreeNode* subtreeWithAllDeepest(TreeNode* root) {
        dfs(root, 0);
        dfs1(root, 0);
        return res;
    }

    // one-pass
    void dfs(TreeNode* node, int depth) {
        if (node == nullptr)
            return;
        count[depth]++;
        maxDepth = max(depth, maxDepth);
        dfs(node->left, depth + 1);
        dfs(node->right, depth + 1);
    }

    // two-pass
    int dfs1(TreeNode* node, int depth) {
        if (node == nullptr)
            return 0;
        int l = dfs1(node->left, depth + 1);
        int r = dfs1(node->right, depth + 1);
        int sum = l + r + (depth == maxDepth);
        if (sum == count[maxDepth] && res == nullptr)
            res = node;
        return sum;
    }
};
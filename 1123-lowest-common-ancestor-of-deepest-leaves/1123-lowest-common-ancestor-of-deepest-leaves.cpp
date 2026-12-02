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
    array<int, 1010> count;
    int maxDepth;
    TreeNode* res;

public:
    TreeNode* lcaDeepestLeaves(TreeNode* root) {
        dfs1(root, 0);
        dfs2(root, 0);
        return res;
    }

    // one-pass, set up memory (count, max-depth)
    void dfs1(TreeNode* node, int depth) {
        if (node == nullptr)
            return;
        count[depth]++;
        maxDepth = max(maxDepth, depth);
        dfs1(node->left, depth + 1);
        dfs1(node->right, depth + 1);
    }

    // two-pass, how many nodes of the deepest it has
    int dfs2(TreeNode* node, int depth) {
        if (node == nullptr)
            return 0;
        auto l = dfs2(node->left, depth + 1);
        auto r = dfs2(node->right, depth + 1);
        int sum = l + r;
        if (depth == maxDepth)
            sum++;
        if (sum == count[maxDepth] && res == nullptr)
            res = node;
        return sum;
    }
};
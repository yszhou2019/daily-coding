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
        vector<TreeNode*> p1{}, p2{};
        dfs(root, p, p1);
        dfs(root, q, p2);

        int i = p1.size() - 1, j = p2.size() - 1;
        while (i >= 0 && j >= 0 && p1[i] == p2[j]) {
            i--;
            j--;
        }
        return p1[i + 1];
    }

    bool dfs(TreeNode* root, TreeNode* p, vector<TreeNode*>& path) {
        if (root == nullptr)
            return false;
        if (root == p || dfs(root->left, p, path) ||
            dfs(root->right, p, path)) {
            path.push_back(root);
            return true;
        }
        return false;
    }
};
/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
public:
    void preorder(TreeNode* root, int targetSum, vector<int>&currPath, vector<vector<int>>&ans){
        // if we have reached the end
        if(!root) return;

        currPath.push_back(root->val);
        // remove to current value from target to find out how much required
        targetSum -= root->val;
        // if its a leaf
        if(!root->left && !root->right){
            // targetSum == 0 means we have the required sum, resulting in a minus would mean we have more than requirement 
            if(targetSum == 0){
                // end of the path add it to the answer
                ans.push_back(currPath);
            }
        }
        preorder(root->left, targetSum, currPath, ans);
        preorder(root->right, targetSum, currPath, ans);

        // going backwards add back the targetSum
        targetSum += root->val;
        currPath.pop_back();
    }
    vector<vector<int>> pathSum(TreeNode* root, int targetSum) {
        // preoder approach
        vector<vector<int>>ans;
        vector<int>currPath;
        preorder(root, targetSum, currPath, ans);
        return ans;
    }

};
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
    bool preorder(TreeNode* root, int &currSum, int targetSum, vector<int>&currPath, vector<vector<int>>&ans){
        // if we have reached the end
        if(!root) return false;

        // add the current value
        currSum += root->val;
        currPath.push_back(root->val);
        // if its a leaf
        if(!root->left && !root->right){
            if(currSum == targetSum){
                // end of the path add it to the answer
                ans.push_back(currPath);
                // remove the current value from the currSum
                currSum -= root->val;
                // pop it from currPath
                currPath.pop_back();
                return true;
            }
            else{
                currSum -= root->val;
                currPath.pop_back();
                return false;
            }
        }
        bool left = preorder(root->left, currSum, targetSum, currPath, ans);
        bool right = preorder(root->right, currSum, targetSum, currPath, ans);

        bool found = left || right;

        currSum -= root->val;
        currPath.pop_back();
        return found;
    }
    vector<vector<int>> pathSum(TreeNode* root, int targetSum) {
        // preoder approach
        vector<vector<int>>ans;
        vector<int>currPath;
        int currSum = 0;
        preorder(root, currSum, targetSum, currPath, ans);
        return ans;
    }

};
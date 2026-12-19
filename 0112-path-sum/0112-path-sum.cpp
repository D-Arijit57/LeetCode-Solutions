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
    bool preorder(TreeNode* root, int &currSum, int targetSum){
        // if we have reached the end return
        if(!root) return false;

        // add the current value of the node to the sum
        currSum += root->val;
        // for a node to be a leaf
        // it shouldn't have any children
        if(!root->left && !root->right){
            if(currSum == targetSum){
                // since we are getting back we also need to remove the current value
                // from the sum we are carrying right now
                currSum -= root->val;
                return true;
            }
            // if the sum is not equal to the target
            // return false
            else {
                currSum -= root->val;
                return false;
            }
        }
    
        // explore left and right subtrees
        bool left = preorder(root->left, currSum, targetSum);
        bool right = preorder(root->right, currSum, targetSum);

        // if it exists in one of the subtrees
        bool found = left || right;

        // moving back from the node 
        // we need to remove the currentvalue from the carrying sum
        currSum -= root->val;
        return found;
    }
    bool hasPathSum(TreeNode* root, int targetSum) {
        // edge case : if the tree is empty
        if(!root) return false;
        // preorder approach
        // root->left->right
        // process and add the current value 
        // check if its the end
        // move forward if not
        // if it is get abck to the parent while removing the current value from it
        int currSum = 0;
        return preorder(root, currSum, targetSum);
    }
};
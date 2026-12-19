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
    int postorder(TreeNode* root, int &maxSum){
        // if its the end return
        if(!root) return 0;

        // explore left and right 
        // getting the best ones as we don't want to include any negative contributions
        // to the path being constructed 
        int left = max(0,postorder(root->left, maxSum));
        int right = max(0,postorder(root->right, maxSum));

        // the recursive state calculates the currPathSum
        // at each node
        // so no need carry currSum 

        // calculate the best complete path passing through the current node
        int currPathSum = root->val + left + right;

        // update the maxSum;
        maxSum = max(maxSum, currPathSum);

        // every recursive function should understand where does the best answer comes from
        // 1. root alone
        // 2. root + best left
        // 3. root + best right
        // to make sure we navigate to the best path
        // eventually leading us to the answer
        return root->val + max(left, right);
    }
    int maxPathSum(TreeNode* root) {
        int maxSum = INT_MIN;
        postorder(root, maxSum);
        return maxSum ;
    }
};
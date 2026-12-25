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
    void inorder(TreeNode* root, vector<int>&nodes){
        // if you have reached the end return
        if(!root) return;

        // explore left
        inorder(root->left, nodes);
        // process current node
        nodes.push_back(root->val);
        // explore right
        inorder(root->right, nodes);
    }
    int kthSmallest(TreeNode* root, int k) {
        // edge case : if the tree is empty
        if(!root) return -1;
        // inorder sequence represents a monotonic sequence of the tree nodes
        // as in BST left < root < right
        // inorder : left -> root -> right
        vector<int>nodes;
        inorder(root, nodes);
        int ans = 0;

       for(int i = 0 ; i <= k - 1 ; i++){
        ans = nodes[i];
       }
       return ans;
       
    }  
};
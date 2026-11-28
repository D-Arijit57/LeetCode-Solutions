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
    vector<int> rightSideView(TreeNode* root) {
        // edge case : if the tree is empty
        if(!root) return {};
        // standing at the right side
        // we have to only take the nodes we see from the right side
        // so at each level the first node we from the right side is the node that goes into the answer
        // means that if for a level the right subtree node doesn't exist then the left subtree node goes into the order
        // so if we can use a level-order traversal
        // we need to put in the last node at the current level
        queue<TreeNode*>levels;
        levels.push(root);
        vector<int>ans;
        while(!levels.empty()){
            int levelSize = levels.size();
            vector<int>currLevel;
            // process the current level and take the last node only
            for(int i = 0 ; i < levelSize ; i++){
                // process the current level
                TreeNode* curr = levels.front();
                levels.pop();

                // if curr is node then only push it
                if(curr){
                    currLevel.push_back(curr->val);
                }
                
                // prepare the next level 
                // by pushing the next subtree rooted 
                // at the immediate left and right child
                if(curr->left) levels.push(curr->left);
                if(curr->right) levels.push(curr->right);
            }
            ans.push_back(currLevel.back());  
        }
        return ans;
    }
};
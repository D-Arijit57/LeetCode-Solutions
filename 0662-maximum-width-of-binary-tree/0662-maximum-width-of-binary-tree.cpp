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
 // the trick here is to assign indices to the nodes
 // just like an array index
 // e.g right - left + 1

 // although keep it in mind that this is a positional indexing scheme
 // not the exact array indexing formula we use
 // positional indexing convention : 
 // for a parent index i :
 // left child : 2 * i, right child : 2 * i + 1
 // Why this convention : 
 // 1. Preserve Conceptual Position : the missing children's position are representated by the gaps in the indices
 // 2. Normalization:  every left most child starts with 0, keeping the indexing state valid 
class Solution {
public:
    int widthOfBinaryTree(TreeNode* root) {
        // edge case : empty tree
        if(!root) return 0;
        // bfs 
        // update if the level width is larger than the max seen
        queue<pair<TreeNode*, unsigned long long>>levels;
        // start node of the level 0 .... n end node of the level
        levels.push({root,0});
        int maxWidth = 1;
        while(!levels.empty()){
            // but levelSize doesn't include null child
            // so the state "maxWidth" is not valid
            int levelSize = levels.size();

            // first index of the current level
            unsigned long long firstIndex = levels.front().second;
            // last index of the current level
            // we would update it while moving towards right 
            unsigned long long lastIndex = 0;

            for(int i = 0 ; i < levelSize ; i++){
                TreeNode* curr = levels.front().first;
                // assign the normalized index
                unsigned long long currIndex = levels.front().second;
                // update the last index, as we are moving through the level (horizontally)
                lastIndex = currIndex - firstIndex;
                levels.pop();
                // prepare for the next level
                // child index rules are - 
                //  left : 2 * i 
                //  right :  2 * i + 1
                if(curr->left) levels.push({curr->left, 2 * currIndex});
                if(curr->right) levels.push({curr->right, 2 * currIndex + 1});
                }
                // we have already go the max index of the level through lastIndex
                // so we can just do + 1 to get the width
                maxWidth = max(maxWidth, (int)(lastIndex + 1));
            }
        return maxWidth; 
    }
};
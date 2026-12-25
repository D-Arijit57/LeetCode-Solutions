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
    void dfs(TreeNode* root, vector<string>&ans, vector<int>&currPath){
        // if you have reached the end return
        if(!root) return;

        // if this is a leaf return
        // leaf : doesn't have any children
        currPath.push_back(root->val);
        if(!root->left && !root->right){
            // make sure to remove the current node
            // before going back
            string temp = "";
            for(int i = 0 ; i < currPath.size() ; i++){
                temp += to_string(currPath[i]) + "->";
            }
            temp.pop_back();
            temp.pop_back();
            // push the path string into the string list
            ans.push_back(temp);
            // before returning back make sure to remove 
            // the current node from the path
            currPath.pop_back();
            return;
        }
        // explore left and right subtrees
        // if there's any
        dfs(root->left, ans, currPath);
        dfs(root->right, ans , currPath);

        // while going backwards
        // remove the node from the path
        currPath.pop_back();
    }
    vector<string> binaryTreePaths(TreeNode* root) {
        // dfs approach
        vector<int>currPath;
        vector<string>ans;
        dfs(root, ans, currPath);
        return ans;
    }
};
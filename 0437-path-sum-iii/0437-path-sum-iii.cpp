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
    void preorder(TreeNode* root, int &cnt, long long &currSum, unordered_map<long long, int>&freq, int targetSum){
        // if you reach the end return 
        if(!root) return;

        // process the node first and add it to the current running sum
        currSum += root->val;
        // at each point check if the required prefix exists or not
        long long req = currSum - targetSum;
        // if it exists then increase the cnt 
        // as that means we have a valid path ending at the current node with the required 
        // target sum
        // count all the matching paths instead of just one path
        if(freq.count(req)) cnt += freq[req];
        // otherwise add it to the map
        // node -> sum
        freq[currSum]++;
        
        // explore left and right
        preorder(root->left, cnt, currSum, freq, targetSum);
        preorder(root->right, cnt, currSum, freq, targetSum);

        // make sure to backtrack when you return from one path
        // remove the occurence first
        // or else updating the currSum might lead to wrong occurence updation
        freq[currSum]--;
        currSum -= root->val;
    }
    int pathSum(TreeNode* root, int targetSum) {
        // edge case:  if its an empty tree
        if(!root) return 0;
        // maintain a hashmap for the prefix sum
        // {prefixSum , frequency of the prefix sum}
        // currPrefix - oldPrefix = targetSum
        // oldPrefix = currPrefix - targetSum
        unordered_map<long long, int>freq;
        // prefix sum 0 has a occurence of 1 initially
        // missing this would make the state of the map invalid
        freq[0] = 1;
        int cnt = 0;
        // use a long long or else it might cause an integer overflow due to constraint
        long long currSum = 0;
        // unlike maximum path sum we have to check all the paths
        // using a preorder as we have to process the node first and check
        // if the required prefix exists in the map or not
        preorder(root, cnt, currSum, freq, targetSum);
        return cnt;
    }
};
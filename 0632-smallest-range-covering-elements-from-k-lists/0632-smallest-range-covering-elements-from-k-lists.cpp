class Solution {
public:
    // custom heap node for navigation for k way merge
    struct heapNode{
        int number;
        int row;
        int col;
    };
    // custom comparator
    struct compare{
        bool operator()(const heapNode &a, const heapNode &b){
            // The smallest number stays at the top.
            return a.number > b.number;
        }
    };
    vector<int> smallestRange(vector<vector<int>>& nums) {
        /* 
        what does garauntee that we don't miss a smaller range ? 

       The smallest candidate is the only element we should advance in the hope of finding a smaller range.

        Why? Because the sorted list guarantees that the replacement won't go backwards. Whatever comes after the smallest element will be greater than or equal to the current smallest, potentially narrowing the range.

        We repeat this process, calculate every valid range, and keep the smallest one in ans.

        This doesn't mean every replacement improves the range. It means we don't skip a potentially better range by advancing the minimum.
        */

        // edge case : if the list is empty
        if(nums.empty()) return {-1,-1};
        int n = nums.size();
        // k way merge helps to keep atleast one element from each list
        // the minHeap here helps to maintain the correct next candidate for our range
        priority_queue<heapNode, vector<heapNode>, compare>minHeap;
        // initially the queue contains [number, row, col]
        // the range should be min(4,0,5) , max(4,0,5) to make sure that we cover atleast one element from k lists 
        int currMax = INT_MIN; // maintains the minimum element we have seen so far
        int currMin = INT_MAX; // maintains the maximum element we have seen so far
        for(int row = 0 ; row < n ; row++){
            // Insert the first element from every list.
            // This guarantees at least one candidate from each list.
            minHeap.push({nums[row][0],row,0});
            currMax = max(currMax, nums[row][0]);
            currMin = min(currMin, nums[row][0]);
        }
        // The initial range is [minimum candidate, maximum candidate].
        vector<int>ans(2,0) ;
        ans =  {currMin, currMax};
        while(!minHeap.empty()){
            auto node = minHeap.top();
            minHeap.pop();
            // current minimum is node.number (minHeap : stores the smallest at the top)
            int diffAns = ans[1] - ans[0];
            int diffCurr = currMax - node.number;
            if(diffAns > diffCurr){
                ans = {node.number, currMax};
            }
            // if the ranges are equal
            else if(diffAns == diffCurr){
                // compare the starts of the range
                // take the smaller one
                if(ans[0] > node.number){
                    ans = {node.number, currMax};
                }
                // else answer stays the same
            }
            int col = node.col;
            // if it's the end of the current list break 
            if(col + 1 >= nums[node.row].size()){
                break;
            }
            // if there are still elements on the list
            // continue 
            minHeap.push({nums[node.row][col + 1], node.row, col + 1});
            // update the currMax
            currMax = max(currMax, nums[node.row][col + 1]);
        }
        return ans;
    }
};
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
            // minHeap : the larger one survives
            return a.number > b.number;
        }
    };
    vector<int> smallestRange(vector<vector<int>>& nums) {
        // edge case : if the list is empty
        if(nums.empty()) return {-1,-1};
        int n = nums.size();
        // k way merge helps to keep atleast one element from each list
        priority_queue<heapNode, vector<heapNode>, compare>minHeap;
        // initially the queue contains [number, row, col]
        // the range should be min(4,0,5) , max(4,0,5) to make sure that we cover atleast one element from k lists 
        int currMax = INT_MIN;
        int currMin = INT_MAX;
        for(int row = 0 ; row < n ; row++){
            minHeap.push({nums[row][0],row,0});
            currMax = max(currMax, nums[row][0]);
            currMin = min(currMin, nums[row][0]);
        }

        // initial range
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
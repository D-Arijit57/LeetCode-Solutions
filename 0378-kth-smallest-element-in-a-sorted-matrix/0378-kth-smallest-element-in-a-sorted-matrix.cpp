class Solution {
public:
    // each heap node stores the minimum values from sorted array, its row index and col index
    struct heap_node{
        int value;
        int row_index;
        int col_index;
    };
    // custom comparator
    // since heap_node doesn't have by default maxheap functionality
    struct compare{
        bool operator()(const heap_node &a, const heap_node &b) const{  
            // minHeap, the larger one survives
            return a.value > b.value;
        }
    };
    int kthSmallest(vector<vector<int>>& matrix, int k) {
        // edge case : if the matrix is empty
        if(matrix[0].empty()) return -1;
        int rows = matrix.size();
        int cols = matrix[0].size();
        // k way merge + minHeap
        priority_queue<heap_node, vector<heap_node>, compare>minHeap;
        // initialize the heap with the first col value of every row
        for(int row = 0 ; row < rows ; row++){
            minHeap.push({matrix[row][0],row,0});
        }

        // extract the elements
        // while moving forward using the column information
        // if the number of elements we have extracted is lesser than k
        // then continue
        int cnt = 0, ans = 0;
        while(!minHeap.empty() && cnt < k){
            auto node = minHeap.top();
            minHeap.pop();

            ans = node.value;
            cnt++;
            if(cnt == k) break;
            // if there are still columns remaining 
            // move forward to the next column using the information of col_index
            if(node.col_index + 1 < cols){
                minHeap.push({ 
                matrix[node.row_index][node.col_index + 1], 
                node.row_index, 
                node.col_index + 1});   
            }
        }
        // the front of the array is the answer
        return ans;
    }
};
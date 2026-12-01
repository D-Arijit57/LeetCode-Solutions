class Solution {
public:
    // {power, row_number} 
    typedef pair<int, int>strong_pair;
    // custom comparator 
    struct compare{
        bool operator()(const strong_pair &a, const strong_pair &b) const{
            // if both a and b rows, powers are the same , then the next row survive
            if(a.first == b.first && a.second < b.second){
                // a has a lower priority than b 
                return a.second < b.second;
            }
            // if soldiers in row a is lesser than soldier in row b
            // b survives
            return a.first < b.first;
        }
    };
    vector<int> kWeakestRows(vector<vector<int>>& mat, int k) {
        int rows = mat.size();

        priority_queue<strong_pair, vector<strong_pair>, compare>maxHeap;

        // iterate the matrix
        for(int row = 0 ; row < rows ; row++){
            // calculate the total number of ones (sum)
            int row_power = accumulate(mat[row].begin(), mat[row].end(),0);
            maxHeap.push({row_power, row});

            if(maxHeap.size() > k) maxHeap.pop();
        }

        // extract top k weakest rows
        vector<int>ans;
        while(!maxHeap.empty()){
            ans.push_back(maxHeap.top().second);
            maxHeap.pop();
        }

        reverse(ans.begin(), ans.end());

        return ans;
    }
};
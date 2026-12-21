class Solution {
public:
    bool searchMatrix(vector<vector<int>>& matrix, int target) {
        // think of the matrix is a falttened array
        // as every row and xol is sorted
        int m = matrix.size();
        int n = matrix[0].size();

        int len = m * n;
        int low = 0, high = len - 1;
        while(low <= high){
            // mid is the candidate element
            int mid = low + (high - low ) /2;

            // division helps to find which row is it
            // as we are counting complete groups
            int curr_row = mid /  n;
            // modulo helps to find the current col
            int curr_col = mid % n;

            if(matrix[curr_row][curr_col] == target) return true;
            if(matrix[curr_row][curr_col] > target){
                high = mid - 1;
            }
            else low = mid + 1;
        }
        return false;
    }
};
class Solution {
public:
    string kthDistinct(vector<string>& arr, int k) {
        // edge case:  if the list is empty
        if(arr.empty()) return "";

        // store the frequency
        unordered_map<string, int>freq;
        for (const auto &it : arr){
            freq[it]++;
        }
        // iterate the map
        for(const auto &s: arr){
            // if the frequency is 1 (i.e distinct)
            // decrement the remaining k
            if(freq[s] == 1){
                k--;
            }
            // if the k reaches 0
            // return the string
            // as that is kth distinct
            if (k == 0) return s;
        }
        // if the whole iteration finished
        // and k is still k > 1
        // then there's no kth distinct string in the array
        return "";
    }
};
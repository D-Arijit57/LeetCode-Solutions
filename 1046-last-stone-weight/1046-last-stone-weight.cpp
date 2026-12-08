class Solution {
public:
    int lastStoneWeight(vector<int>& stones) {
        // edge case : if the array is empty 
        if(stones.empty()) return 0;
        int n = stones.size();
        // use a maxHeap so that the top elements get the priority
        priority_queue<int>maxHeap;

        // initialize the heap
        for(int i = 0 ; i < n ; i++){
            maxHeap.push(stones[i]);
        }
        int elem1 = 0, elem2 = 0;
        while(maxHeap.size() >= 2){
            elem1 = maxHeap.top();
            maxHeap.pop();
            elem2 = maxHeap.top();
            maxHeap.pop();
            
            if(elem1 != elem2){
                maxHeap.push(elem1 - elem2);
            }
        }
        return maxHeap.empty() ? 0 : maxHeap.top();
    }
};
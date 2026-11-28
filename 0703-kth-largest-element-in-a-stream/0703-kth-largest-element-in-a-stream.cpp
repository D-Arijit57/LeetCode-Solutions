// implementation of minHeap
class KthLargest {
private: 
    int k;
    vector<int>heap;
    
    // heapifyUp() | insertion 
    void heapifyUp(int i){
        // if i == 0 then the element (pushed) is already at the right position
        while(i > 0){
             // no need for floor 
             // integer division already truncates it
            int parent = (i - 1) / 2;

            if(heap[parent] <= heap[i]) break;

            swap(heap[parent], heap[i]);
            i = parent;
        }
        
    }

    // heapifyDown() | deletion 
    void heapifyDown(int i){
        int n = heap.size();

        while(true){
            int smallest = i;
            int left = 2 * i + 1;
            int right = 2 * i + 2;

            if(left < n && heap[left] < heap[smallest]) smallest = left;

            if(right < n && heap[right] < heap[smallest]) smallest = right;

            if(smallest == i) break;

            swap(heap[i], heap[smallest]);
            i = smallest;
        }
    }

    // to pop the minimum element if the heap size exceeds k
    // also calls heapifyDown() for restructuring
    void popRoot(){
        heap[0] = heap.back();
        heap.pop_back();

        if(!heap.empty()){
            heapifyDown(0);
        }
    }

    // to push the value in the heap
    // also calls heapifyUp() for the restructuring
    void push(int val){
        heap.push_back(val);
        heapifyUp(heap.size() - 1);

        if(heap.size() > k){
            popRoot();
        }
    }

public:
    // it initializes the object
    KthLargest(int k, vector<int>& nums) {
        this->k = k;

        for(const int &num : nums){
            push(num);
        }
    }
   
    // adds the element and returns the kth largest in the stream
    // maintain a minHeap of size k 
    int add(int val) {
        push(val);
        return heap[0];
    }
};

/**
 * Your KthLargest object will be instantiated and called as such:
 * KthLargest* obj = new KthLargest(k, nums);
 * int param_1 = obj->add(val);
 */
// implementation of minHeap
class KthLargest {
private: 
    int k;
    vector<int>heap;
    
    // heapifyUp() | insertion 
    void heapifyUp(int i){ // O(log K)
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
    void heapifyDown(int i){ // O(log K)
        int n = heap.size();

        while(true){
            int smallest = i;
            // left and right formula (locate them)
            int left = 2 * i + 1;
            int right = 2 * i + 2;
            
            // now compare the last element which we just replaced with both of its children
            // and swap it with the smaller one
            if(left < n && heap[left] < heap[smallest]) smallest = left;
            if(right < n && heap[right] < heap[smallest]) smallest = right;

            // if the smallest element is already at the current index            
            if(smallest == i) break;
            
            // swap the smallest
            swap(heap[i], heap[smallest]);
            // set the current index to smallest
            i = smallest;
        }
    }

    // to pop the minimum element if the heap size exceeds k
    // also calls heapifyDown() for restructuring
    void popRoot(){
        // replace the root with the last element (1st step in heapifyDown())
        heap[0] = heap.back();
        // remove the same element from the last as we have placed it in the root
        heap.pop_back();

        if(!heap.empty()){
            // we pass zero as in heapifyDown() we remove the root 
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
    KthLargest(int k, vector<int>& nums) { // O(N log K)
        this->k = k;
        // push values from num into heap
        for(const int &num : nums){
            push(num);
        }
    }
   
    // adds the element and returns the kth largest in the stream
    // maintain a minHeap of size k 
    int add(int val) { // O( log K)
        push(val);
        return heap[0];
    }
};

/**
 * Your KthLargest object will be instantiated and called as such:
 * KthLargest* obj = new KthLargest(k, nums);
 * int param_1 = obj->add(val);
 */
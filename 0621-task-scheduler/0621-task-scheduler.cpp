class Solution {
public:
    // prioritize by remaining frequency
    typedef pair<int, char>task;
     
    struct compare{
        bool operator()(const task &a, const task &b) const{
            // maxHeap:
            return a.first < b.first;
        }
    };
    int leastInterval(vector<char>& tasks, int n) {
        // The most frequent tasks determine the minimum spacing required in the schedule.
        // that's why we need to prioritize the tasks with maximum occurences
        // so we need a maxHeap

        // initialize the map
        unordered_map<char, int>freqMap;
        for(char const &task : tasks){
            freqMap[task]++;
        }

        // priority queue to prioritize by value
        priority_queue<task, vector<task>, compare>maxHeap;

        // initialize the queue
        for(auto it : freqMap){
            maxHeap.push({it.second, it.first});
        }

        int intervalCnt = 0;
        // used stores tasks that have been executed in the current cycle but still have remaining occurrences.
        vector<pair<int, char>>used;
        // extract while keeping the track of how many cpu intervals are required
        while(!maxHeap.empty()){
           used.clear();

            // each cycle has atmost n + 1 intervals
            // for example A->B->C->A, n = 2
            // A can be executed again after n + 1 cycle
            for(int i = 0 ; i < n + 1; i++){
                // if there are no more tasks left
                if(!maxHeap.empty()) {
                // extract the task with the highest occurence
                auto curr = maxHeap.top();
                maxHeap.pop();
                // we have excuted this task once 
                // so decrement its frequency
                curr.first--;
                // store if the current task still has occurences left (we still need to execute it)
                if(curr.first > 0){
                    used.push_back(curr);
                    }
                    // count one interval
                    intervalCnt++;
                }
                // if the heap is empty and there are still tasks left to execute
                /*
                    A: 2 
                    B: 1
                    Interval	Operation	Heap	Used
                        1	    Execute A	B:1	    A:1
                        2	    Execute B	Empty	A:1
                        3	    Idle	    Empty	A:1
                */
                else if(!used.empty()){
                    // pending tasks exists : count an idle interval
                    // since the before n intervals we cannot execute the same task again.
                    intervalCnt++;
                }
                // if all the tasks are executed
                // used:  empty
                // heap: empty 
                else{
                    break;
                }
            }
            // Make unfinished tasks available for the next cycle
            // A task that was unavailable during the current cycle becomes eligible for execution again after the cycle has passed.
            // e.g : A : 3 , n = 2
            // first cycle: A -> _ -> _ -> available (A)
            for(auto const &task : used){
                maxHeap.push(task);
            }
        }
        return intervalCnt;
    }
};
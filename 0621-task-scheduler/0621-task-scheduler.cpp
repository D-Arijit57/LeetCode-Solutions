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
                auto pair = maxHeap.top();
                maxHeap.pop();
                // decrement its frequency
                pair.first--;
                // store if the current task still has occurences left
                if(pair.first > 0){
                    used.push_back(pair);
                    }
                    // count one interval
                    intervalCnt++;
                }
                else if(!used.empty()){
                    // pending tasks exists : count an idle interval
                    // since the before n intervals we cannot execute the same task again.
                    intervalCnt++;
                }
                // if all the tasks are executed
                else{
                    break;
                }
            }
            // Make unfinished tasks available for the next cycle
            for(auto const &task : used){
                maxHeap.push(task);
            }
        }
        return intervalCnt;
    }
};
class Solution {
public:
    // feasbility function :
    bool canCarry(vector<int>&people, int mid, int limit){
            int n = people.size();
            int boatCnt = 0, currWeight = 0;

            int left = 0, right = people.size() - 1;
            // check if the required boats are lesser than the candidate
            // a simple sequential choosing won't work here, we would need the most optimal options for a single boat 
            // for example [5,1,4,2] limit = 6, we simply can't just sort it [1,2,4,5] and do [1,2],[4],[5]
            // this is not optimal
            // actual answer: 2 -> [1,5],[2,4]
            while(left <= right){
                // both can share the both
                // onboard both of them
                // (at max 2 people on board)
                if(people[left] + people[right] <= limit){
                    currWeight += people[right] + people[left];
                    left++;
                    right--;
                    }
                // prioritize the person with more weight if one of them can onboard
                else{
                    currWeight += people[right];
                    right--;
                }
                // for every boat we make the optimal choice for people possible
                // so before increasing the boat count we have already made that choice
                // the reason why we don't need put a restriction separately
                boatCnt++;
                // if boatCnt is more than the candidate we need more number of boats
                if(boatCnt > mid) return false;
            }
            return true;
    }
    int numRescueBoats(vector<int>& people, int limit) {
        // edge case: empty array
        if(people.empty()) return 0;
        // for greedy choice
        sort(people.begin(), people.end());
        // binary search
        // there are infinite number of boats 
        // search space : number of boats
        // it starts from 1 goes to INT_MAX 
        // each boat can carry the given "limit"
        // searcch monotonicity: FFFFTTTTTT
        int low = 1, high = INT_MAX;
        while(low < high){
            // mid represent candidate (number of boat)
            int mid = low + (high - low) / 2;
            // if the number of boats can carry the given number of people
            // look for a lesser number of boats
            if(canCarry(people, mid, limit)){
                high = mid;
            }
            else low = mid + 1;
        }
        return low;
    }
};
class Solution {
public:
    int numRescueBoats(vector<int>& people, int limit) {
        // we can use a simple two pointer solution
        // two pointer + greedy
        sort(people.begin(), people.end());
        int n = people.size();
        int left = 0, right = people.size() - 1;
        int boatCnt = 0;
        while(left <= right){
            // at most two people at a time
            // so for that to happen we need the optimal choice possible
            // pairing the lightest witht the heaviest
            if(people[left] + people[right] <= limit){
                left++;
                right--;
            }
            // pick the heavier person if both can't fit
            else right--;
            boatCnt++;
        }
        return boatCnt;
    }
};
class Solution {
public:
    double findTimeRequired(int position, int speed, int destination){
        return (double)(destination - position) / speed;
    }
    int carFleet(int target, vector<int>& position, vector<int>& speed) {
        // the following list represents the sorted sequence of cars and their speeds
        // in descending order 
        vector<pair<int,int>>carDist;
        for(int i = 0 ; i < position.size(); i++){
            carDist.push_back({position[i], speed[i]});
        }

        // sort the list in descending order
        sort(carDist.begin(), carDist.end(), greater<pair<int,int>>());

        // stack's top represents time to reach the target (monotonically decreasing stack)
        // target - position = distance
        // distance / speed = time
        // A car close to the destination can influence the car behind it
        stack<double>st;
        int cntFleet = 0;
        for(auto const& car : carDist){
            double currTime = findTimeRequired(car.first, car.second, target);

            // if currTime > st.top(); 
            // means this car cannot catch up to the older fleet
            // so start a new one
            if(st.empty() || currTime > st.top()){
                st.push(currTime);
                cntFleet++;
            }
            // we don't need to update the older entries
            // as the stack only helps to maintain whe
        }
        return cntFleet;
    }
};
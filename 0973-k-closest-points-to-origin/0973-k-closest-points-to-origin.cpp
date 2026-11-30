class Solution {
public:
    // type alias for type to store inside priority queue
    // {distance , co-oridnate}
    typedef pair<double, vector<int>>distancePair;
    vector<vector<int>> kClosest(vector<vector<int>>& points, int k) {
        if(points.empty()) return {};
        // using a maxHeap 
        // maintain a size k
        // store according to distances
        priority_queue<distancePair>maxHeap;

        for(int i = 0 ; i < points.size(); i++){
            double distance = hypot(points[i][0] - 0, points[i][1] - 0);
            // prioritize by the distances
            maxHeap.push({distance, points[i]});
            if(maxHeap.size() > k) maxHeap.pop();
        }

        // extract the points from the maxHeap
        vector<vector<int>>ans;
        while(!maxHeap.empty()){
            ans.push_back(maxHeap.top().second);
            maxHeap.pop();
        }

        return ans;
    }
};
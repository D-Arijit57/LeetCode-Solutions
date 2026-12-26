class Solution {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {
        // edge case : if there are no bulbs
        if(bulbs.empty()) return {};

        int n = bulbs.size();
        // initial values are false
        // so we can use a hashmap
        // if we haven't seen them twice they, the values stay
        // otherwise they need to be removed

        // every element should have odd frequency
        map<int,int>bulbsFreq;

        // initialize the map with frequencies
        for(int i = 0 ; i < n ; i++){
            bulbsFreq[bulbs[i]]++;
        }


        vector<int>ans;
        // iterate the map
        // and only put the elements which have a odd frequency
        for(auto const& bulb : bulbsFreq){
            if(bulb.second % 2 != 0){
                ans.push_back(bulb.first);
            }
        }

        return ans;
    }
};
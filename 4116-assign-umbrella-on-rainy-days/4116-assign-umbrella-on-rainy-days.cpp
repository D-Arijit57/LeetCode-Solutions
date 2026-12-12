class Solution {
public:
    vector<string> assignUmbrella(vector<int>& rain) {
            int n = rain.size();

        vector<string>ans(n, "None");
        int aliceCnt = 0, bobCnt = 0;
        for(int i = 0 ; i < n ; i++){
            bool aliceNeeds = (i < n - 1 && rain[i] == 1 && rain[i + 1] == 1);
            bool bobNeeds = (rain[i] ==  1);

            if(aliceNeeds && bobNeeds){
                if(aliceCnt <= bobCnt){
                    ans[i] = "Alice";
                    aliceCnt++;
                }
                else{
                    ans[i] = "Bob";
                    bobCnt++;
                }
            }
            else if(bobNeeds){
                ans[i] = "Bob";
                bobCnt++;
            }
        }

        return ans;
    }
};
class Solution {
public:
    vector<int> asteroidCollision(vector<int>& asteroids) {
        if(asteroids.empty()) return {};
        // monotonically increasing stack
        int n = asteroids.size();
        stack<int>st;
        st.push(asteroids[0]);
        for(int i = 1; i < n ;i++){
            // they only collied if their signs are not the same
            // if they collide the larger one survives
            // negatice means left, positive means right
            // so if there is only this condition {+, -} they collide
            // as the first one is moving right and the second one is moving left
            // {+,+} doesn't collied (same direction)
            // {- , -} , {-, +} they go for the same (the second ones are moving away from each other)

            // for the current asteroid maintain a state
            // if the asteroid is alive or not
            // if it gets destroyed then there's no need to push it into the stack
            // as the stack only represents the surviving asteroids in the increasing monotonical order
            bool alive = true;
            
            // alive should be included in the condition as well
            // as without it, there could be an infinite loop problem
            // also conceptually the asteroid should be alive in the first place to continue checking 
            while(alive && !st.empty() && (st.top() > 0 && asteroids[i] < 0)){
                // if both of the asteroids are of the same size
                // destroy them both
                if(abs(st.top()) == abs(asteroids[i])){
                    st.pop();
                    alive = false;
                }
                // if the incoming one is smaller than the previous one
                // destory the current asteroid
                else if(abs(st.top()) > abs(asteroids[i])){
                    alive = false;
                }
                // stack top destroyed continue checking
                // the incoming one is larger than the top
                else{
                    st.pop();
                }
            } 
            // before pushing check if the asteroid is alive or not
            // if not then continue to the next asteroid
            if(!alive) continue;
            // no collision survives
            st.push(asteroids[i]);
        }
        // extract the values
        // before that reverse first
        // as stack gets it reversed
        vector<int>ans;
        while(!st.empty()){
            int ast = st.top();
            ans.push_back(ast);
            st.pop();
        }
        reverse(ans.begin(), ans.end());
        return ans;
    }
};
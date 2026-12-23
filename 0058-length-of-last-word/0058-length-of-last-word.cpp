class Solution {
public:
    int lengthOfLastWord(string s) {
        if(s.empty()) return 0;
        int cntLen = 0;
        int i = s.size() - 1;
        // skip trailing spaces
        while(i >= 0 && s[i] == ' '){
            i--;
        }
        // cnt the characters of the last word
        while(i >= 0 && s[i] != ' '){
            cntLen++;
            i--;
        }
        return cntLen;
    }
};
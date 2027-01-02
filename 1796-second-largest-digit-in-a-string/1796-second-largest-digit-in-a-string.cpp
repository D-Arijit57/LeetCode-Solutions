class Solution {
public:
    int secondHighest(string s) {
      set<int>elements;
      for(int i = 0 ; i < s.size(); i++){
        if(s[i] >= 48 && s[i] <= 57){
            int elem = s[i] - '0';
            elements.insert(elem);
        }
      }
      // if there are no distinct numerical elements or only single element (first largest)
      if(elements.empty() || elements.size() <= 1) return -1;
      // advance to the next element
      // as set stores in a sorted order
      auto it = next(elements.rbegin(), 1);
      return *it;
    }
};
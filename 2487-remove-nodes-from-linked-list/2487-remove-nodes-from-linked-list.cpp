/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     ListNode *next;
 *     ListNode() : val(0), next(nullptr) {}
 *     ListNode(int x) : val(x), next(nullptr) {}
 *     ListNode(int x, ListNode *next) : val(x), next(next) {}
 * };
 */
class Solution {
public:
    ListNode* removeNodes(ListNode* head) {
        // the problem asks to maintain a linkedlist
        // with a monotonically decreasing order
        stack<ListNode*>st;
        ListNode* temp = head;
        // we are trying to maintain a monotonically decreasing stack
        // so that the top is always the smallest compare the to elements before
        while(temp){
            // while there are still values which are smaller than the current node's value
            // pop
            while(!st.empty() && st.top()->val < temp->val){
                st.pop();
            }
            st.push(temp);
            temp = temp->next;
        }
        // since stack is in reverse order the top one would be the last element in the list
        // so make sure you assign its next to null before starting the extraction 
        ListNode dummy(0);
        dummy.next = nullptr;
        // extract the values and create a new list
        // assigning it backwards
       while(!st.empty()){
            auto node = st.top();
            st.pop();
            node->next = dummy.next;
            dummy.next = node;
        }
        return dummy.next;
    }
};
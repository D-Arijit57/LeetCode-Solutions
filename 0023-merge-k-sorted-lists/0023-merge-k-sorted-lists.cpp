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
    // minHeap
    struct compare{
        bool operator()(const ListNode* a, const ListNode* b){
            return a->val > b->val;
        }
    };
    ListNode* mergeKLists(vector<ListNode*>& lists) {
        // k-way merge
        if(lists.empty()) return nullptr;       
        
        priority_queue<ListNode*, vector<ListNode*>, compare>minHeap;

        // initalize the first set of nodes
        for(auto head : lists){
            // if the head exists for the list
            // push the head
            if(head) minHeap.push(head);
        }
        // creating a dummy node
        // it would point to the head of the merge list 
        ListNode dummy(0);
        ListNode* temp = &dummy;
        // extract from the list
        // and create a new linkedlist
        while(!minHeap.empty()){
            ListNode* currNode = minHeap.top();
            minHeap.pop();

            ListNode* successor = currNode->next;
            temp->next = currNode;
            temp = currNode;
            // if only the next pointer exists
            // or else you would push nullptr
            if(successor){
                minHeap.push(successor);
            }
            // temp is at the end now
            // point it to nullptr
            temp->next = nullptr;
        }
        return dummy.next;
    }
};
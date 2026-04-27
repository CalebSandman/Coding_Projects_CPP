#include <iostream>
#include <cstdlib>

using namespace std;

struct Node
{
    int val;
    Node* next;
};

class List
{
    Node* head;
    Node* tail;
    Node* cur;

    Node* reverseList(Node* cur)
        {
            if(cur->next == nullptr) //if at the last node return it
                return cur;
                
            Node* newHead = reverseList(cur->next); //takes us to the last node before reversing. Last node becomes the new head

            cur->next->next = cur;  //the next node point back to the current one
            cur->next = nullptr;    //the current node points to null

            return newHead; //last node is returned up through all finction calls
        }

    public:
        List() : head(nullptr), tail(nullptr), cur(nullptr) {}

        void add(int x)
        {
            Node* newNode = new Node;
            newNode->val = x;
            newNode->next = nullptr;

            if(head == nullptr)
            {
                head = newNode;
                tail = newNode;
            }
            else
            {
                tail->next = newNode;
                tail = newNode;
            }
        }

        void printList()
        {
            cur = head;
            while(cur != nullptr)
            {
                cout << cur->val << endl;
                cur = cur->next;
            }
        }

        void reverseList()
        {
            tail = head;
            head = reverseList(head);
        }        
};

int main()
{
    List myList;

    myList.add(10);
    myList.add(20);
    myList.add(30);

    cout << "Original list" << endl;
    myList.printList();
    myList.reverseList();
    cout << "Reversed list" << endl;
    myList.printList();

    return EXIT_SUCCESS;
}
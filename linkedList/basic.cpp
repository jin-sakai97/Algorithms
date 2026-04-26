#include <iostream>
using namespace std;

class Node {
public:
    int data;
    Node* next;

    Node(int val) {
        data = val;
        next = NULL;
    }
};

class List {
    Node* head;
    Node* tail;

public:
    List() {
        head = tail = NULL;
    }

    // ✅ Push at front - O(1)
    void push_front(int val) {
        Node* newNode = new Node(val);
        if (head == NULL) {
            head = tail = newNode;
            return;
        }
        newNode->next = head;
        head = newNode;
    }

    // ✅ Push at back - O(1) with tail pointer
    void push_back(int val) {
        Node* newNode = new Node(val);
        if (head == NULL) {
            head = tail = newNode;
            return;
        }
        tail->next = newNode;
        tail = newNode;
    }

    // ✅ Pop from front - O(1) + handle tail when list becomes empty
    void pop_front() {
        if (head == NULL) {
            cout << "List is empty\n";
            return;
        }

        Node* temp = head;
        head = head->next;
        
        // 🔑 Critical: Update tail if list becomes empty
        if (head == NULL) {
            tail = NULL;
        }
        
        temp->next = NULL;  // Good practice: isolate before delete
        delete temp;
    }

    // ✅ Pop from back - O(n) for singly linked list + handle single-node case
    void pop_back() {
        if (head == NULL) {
            cout << "List is empty\n";
            return;
        }

        // 🔑 Handle single-node case
        if (head == tail) {
            delete head;
            head = tail = NULL;
            return;
        }

        // Find node BEFORE tail
        Node* temp = head;
        while (temp->next != tail) {
            temp = temp->next;
        }

        delete tail;
        tail = temp;
        tail->next = NULL;
    }

    // ✅ Insert at position - with proper bounds checking + tail update
    void insert(int val, int pos) {
        if (pos < 0) {
            cout << "invalid position" << endl;
            return;
        }

        if (pos == 0) {
            push_front(val);
            return;
        }

        Node* temp = head;
        for (int i = 0; i < pos - 1; i++) {
            if (temp == NULL) {
                cout << "invalid position\n";
                return;
            }
            temp = temp->next;
        }

        // 🔑 CRITICAL: Check AFTER loop too!
        if (temp == NULL) {
            cout << "invalid position\n";
            return;
        }

        Node* newNode = new Node(val);
        newNode->next = temp->next;
        temp->next = newNode;

        // 🔑 Update tail if we inserted at the end
        if (newNode->next == NULL) {
            tail = newNode;
        }
    }

    // ✅ Search - returns index or -1 if not found
    int search(int key) {
        Node* temp = head;
        int idx = 0;

        while (temp != NULL) {
            if (temp->data == key) {
                return idx;
            }
            temp = temp->next;
            idx++;
        }
        return -1;
    }

    // ✅ Print list - with consistent formatting
    void printll() {
        if (head == NULL) {
            cout << "The List is empty." << endl;
            return;
        }

        Node* temp = head;
        while (temp != NULL) {
            cout << temp->data << " -> ";
            temp = temp->next;
        }
        cout << "NULL" << endl;
    }

    //Get size of list (optional but useful!)
    int size() {
        int count = 0;
        Node* temp = head;
        while (temp != NULL) {
            count++;
            temp = temp->next;
        }
        return count;
    }

    //Destructor to prevent memory leaks!
    ~List() {
        while (head != NULL) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
        tail = NULL;
    }
};

// ✅ Test Driver
int main() {
    List ll;
    
    cout << "Testing push_front\n";
    ll.push_front(1);
    ll.push_front(2);
    ll.push_front(3);
    ll.printll();  // Expected: 3 -> 2 -> 1 -> NULL

    cout << "\nTesting push_back\n";
    ll.push_back(4);
    ll.push_back(5);
    ll.push_back(6);
    ll.printll();  // Expected: 3 -> 2 -> 1 -> 4 -> 5 -> 6 -> NULL

    cout << "\nTesting pop_front\n";
    ll.pop_front();
    ll.printll();  // Expected: 2 -> 1 -> 4 -> 5 -> 6 -> NULL

    cout << "\nTesting pop_back\n";
    ll.pop_back();
    ll.printll();  // Expected: 2 -> 1 -> 4 -> 5 -> NULL

    cout << "\nTesting insert\n";
    ll.insert(3, 0);      // Insert at head
    ll.printll();         // Expected: 3 -> 2 -> 1 -> 4 -> 5 -> NULL
    
    ll.insert(6, 5);      // Insert at tail (valid)
    ll.printll();         // Expected: 3 -> 2 -> 1 -> 4 -> 5 -> 6 -> NULL
    
    ll.insert(99, 10);    // Invalid position - should print error
    ll.printll();         // Should remain unchanged

    cout << "\nTesting search\n";
    cout << "Index of 4: " << ll.search(4) << endl;   // Expected: 3
    cout << "Index of 99: " << ll.search(99) << endl; // Expected: -1

    cout << "\nTesting edge: pop until empty\n";
    while (ll.search(3) != -1) {  // Just demo: remove until 3 is gone
        ll.pop_front();
        ll.printll();
    }

    cout << "\nFinal cleanup (destructor will run)\n";   //That's it
    return 0;
}

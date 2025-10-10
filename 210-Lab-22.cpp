//COMSC-210|Lab-22|Ethan Aylard
//IDE used: Visual Studio Code
//Purpose: Implement a doubly linked list from canvas and upgrade it to include a destructor that deletes all nodes in the list.

#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;
const int MIN_NR = 10, MAX_NR = 99, MIN_LS = 5, MAX_LS = 20;

class DoublyLinkedList {
private:
struct Node {
    int data;
    Node* prev;
    Node* next;
    Node(int val, Node* p = nullptr, Node* n = nullptr) {
        data = val;
        prev = p;
        next = n;
    }
};

    Node* head;
    Node* tail;
public:
// constructor
    DoublyLinkedList() { head = nullptr; tail = nullptr; }

// methods

//This method will delete a node by ist position. It also covers if the head or tail node is deleted.
void delete_pos() {
    bool valid = false;
    if (!head) return; // Empty list
    int position;
    //Getting a valid position from the user
    while (!valid) {
        cout << "Enter the position of the node to delete (0-based index): ";
        cin >> position;
        if (!cin.fail()) {
            valid = true;
        } else {
            cout << "Position must be an integer. Try again.\n";
            cin.clear();
            cin.ignore(1000, '\n');
        }
    }
    
    //Making sure the position is at least 0
    if (position < 0) {
        cout << "Position must be >= 0." << endl;
        return;
    }
    // Traverse to the node at the specified position
    Node* temp = head;
    for (int i = 0; i < position && temp; ++i)
        temp = temp->next;
    // If position is greater than the number of nodes
    if (!temp) {
        cout << "Position exceeds list size. Node not deleted.\n";
        return;
    }
    // Unlink the node from the list
    if (temp->prev) {
        temp->prev->next = temp->next;
    } 
    // If head is to be deleted
    else {
        head = temp->next; 
    }
    // If tail is to be deleted
    if (temp->next) {
        temp->next->prev = temp->prev;
    } 
    else {
        tail = temp->prev; // Deleting the tail
    }
    delete temp;
}

//This method will delete the head node of the list.
void pop_front() {
    if (!head) return; // Empty list
    Node* temp = head;
    head = head->next;
    if (head) head->prev = nullptr;
    else tail = nullptr; // List became empty
    delete temp;
}

//This method will delete the tail node of the list.
void pop_back() {
    if (!tail) return; // Empty list
    Node* temp = tail;
    tail = tail->prev;
    if (tail) tail->next = nullptr;
    else head = nullptr; // List became empty
    delete temp;
}

//This method will add a node to the end of the list.
void push_back(int value) {
    Node* newNode = new Node(value);
    if (!tail) // if there's no tail, the list is empty
    head = tail = newNode;
    else {
    tail->next = newNode;
    newNode->prev = tail;
    tail = newNode;
    }
}

//This method will add a node to the front of the list.
void push_front(int value) {
    Node* newNode = new Node(value);
    if (!head) // if there's no head, the list is empty
    head = tail = newNode;
    else {
    newNode->next = head;
    head->prev = newNode;
    head = newNode;
    }
}

//This method will insert a node after a specified position.
void insert_after(int value, int position) {
    if (position < 0) {
    cout << "Position must be >= 0." << endl;
    return;
    }

    Node* newNode = new Node(value);
    if (!head) {
    head = tail = newNode;
    return;
    }

    Node* temp = head;
    for (int i = 0; i < position && temp; ++i)
    temp = temp->next;

    if (!temp) {
    cout << "Position exceeds list size. Node not inserted.\n";
    delete newNode;
    return;
    }

    newNode->next = temp->next;
    newNode->prev = temp;
    if (temp->next)
    temp->next->prev = newNode;
    else
    tail = newNode; // Inserting at the end
    temp->next = newNode;
}

//This method will delete a node by its value.
void delete_val(int value) {
    if (!head) return; // Empty list
    Node* temp = head;
    while (temp && temp->data != value)
    temp = temp->next;
    
    if (!temp){ // Value not found
        cout << "Value " << value << " not found in the list. Node not deleted.\n";
        return; 
    }
    if (temp->prev) {
    temp->prev->next = temp->next;
    }

    else {
    head = temp->next; // Deleting the head
    }
    if (temp->next) {
    temp->next->prev = temp->prev;
    } 
    
    else {
    tail = temp->prev; // Deleting the tail
    }

    delete temp;
}

//This method will print the list from head to tail.
void print() {
    Node* current = head;
    if (!current) return;

    while (current) {
    cout << current->data << " ";
    current = current->next;
    }

    cout << endl;
}

//This method will print the list from tail to head.
void print_reverse() {
    Node* current = tail;
    if (!current) return;

    while (current) {
        cout << current->data << " ";
        current = current->prev;
    }

    cout << endl;
}
// destructor
~DoublyLinkedList() {
    while (head) {
    Node* temp = head;
    head = head->next;
    delete temp;
    }
}
};


// Driver program
int main() {

    srand(time(0));
    bool valid = false;
    DoublyLinkedList list;
    int size = rand() % (MAX_LS-MIN_LS+1) + MIN_LS;

    // Populate the list with random values
    for (int i = 0; i < size; ++i)
    list.push_back(rand() % (MAX_NR-MIN_NR+1) + MIN_NR);
    // Print the list front and back
    cout << "List forward: ";
    list.print();
    cout << "List backward: ";
    list.print_reverse();

    // Test the deleting methods:
    //delete the node at the front:
    cout << "Popping front.\n";
    list.pop_front();
    cout << "List forward: ";
    list.print();

    //delete the node at the back:
    cout << "Popping back.\n";
    list.pop_back();
    cout << "List forward: ";
    list.print();

    //delete a node by its value:
    while (!valid) {
        cout << "Enter a value to delete: ";
        int val;
        cin >> val;
        if (!cin.fail()) {
            valid = true;
            list.delete_val(val);
        } else {
            cout << "Value must be an integer. Try again.\n";
            cin.clear();
            cin.ignore(1000, '\n');
        }
    }
    cout << "List forward: ";
    list.print();

    //delete a node by its position:
    list.delete_pos();
    cout << "List forward: ";
    list.print();

    //Completely delete the list, then try to print it:
    cout << "Deleting list, then trying to print.\n";
    list.~DoublyLinkedList();
    cout << "List forward: ";
    list.print();

return 0;
}

#include <iostream>

using namespace std;

// Node structure for singly circular linked list
struct Node {
    int data;
    Node* next;

    Node(int val) : data(val), next(nullptr) {}
};

// Function to create a circular linked list with n nodes
Node* createCircularList(int n) {
    if (n <= 0) return nullptr;

    // Create the first node
    Node* head = new Node(1);
    Node* current = head;

    // Create remaining nodes
    for (int i = 2; i <= n; i++) {
        current->next = new Node(i);
        current = current->next;
    }

    // Make it circular by connecting last node to first node
    current->next = head;

    return head;
}

// Function to solve Josephus problem
void josephus(int n, int m) {
    // Create circular linked list
    Node* head = createCircularList(n);
    Node* current = head;
    Node* prev = nullptr;

    // Find the last node (to keep prev pointer correct initially)
    Node* temp = head;
    while (temp->next != head) {
        temp = temp->next;
    }
    prev = temp;

    // Delete nodes one by one
    while (current->next != current) {  // While more than one node remains
        // Count m-1 steps (since we start counting from current node as 1)
        for (int i = 1; i < m; i++) {
            prev = current;
            current = current->next;
        }

        // Output the node to be deleted
        cout << current->data << endl;

        // Remove current node
        prev->next = current->next;
        Node* toDelete = current;
        current = current->next;
        delete toDelete;
    }

    // Output the last remaining node
    cout << current->data << endl;

    // Delete the last node to avoid memory leak
    delete current;
}

int main() {
    int n, m;
    cin >> n >> m;

    josephus(n, m);

    return 0;
}

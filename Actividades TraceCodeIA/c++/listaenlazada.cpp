#include <iostream>

using namespace std;

struct Node {
    int data;
    Node* next;
    Node(int val) : data(val), next(nullptr) {}
};

class LinkedListCycle {
public:
    bool detectAndRemoveCycle(Node* head) {
        if (!head || !head->next) {
            return false;
        }

        Node* slow = head;
        Node* fast = head;
        bool hasCycle = false;

        while (fast != nullptr && fast->next != nullptr) {
            slow = slow->next;
            fast = fast->next->next;

            if (slow == fast) {
                hasCycle = true;
                break;
            }
        }

        if (!hasCycle) {
            return false;
        }

        slow =head;

        if (slow == fast) {
            Node* current = fast;
            while (current->next != fast) {
                current = current->next;
            }
            current->next = nullptr;
            return true;
        }

        while (slow != fast) {
            slow = slow->next;
            fast = fast->next;
        }

        Node* predecessor = fast;
        while (predecessor->next != fast) {
            predecessor = predecessor->next;
        }
        predecessor->next = nullptr;
        return true;
    }
};

void printList(Node* head) {
    Node* current = head;
    int count = 0;
    while (current != nullptr && count < 20) {
        cout << current->data << " -> ";
        current = current->next;
        count++;
    }
    cout << "NULL\n";
}
int main() {
    Node* head = new Node(1);
    head->next = new Node(2);
    head->next->next = new Node(3);
    head->next->next->next = new Node(4);
    head->next->next->next->next = new Node (5);

    head->next->next->next->next->next = head->next->next;

    LinkedListCycle solver;

    cout << "Estado inicial (intentando imprimir con ciclo detectado):\n";
    printList(head);

    bool cycleDetected = solver.detectAndRemoveCycle(head);

    if (cycleDetected) {
        cout << "\n!ciclo detectado y eliminado con exito!\n";
    }   else {
        cout << "\nNo se encontro ningun ciclo.\n";
    }

    cout << "Estado final de la lista :\n";
    printList(head);

    Node* current = head;
    while (current !=nullptr) {
        Node* nextNode = current->next;
        delete current;
        current = nextNode;
    }
    return 0;
}
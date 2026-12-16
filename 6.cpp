#include <iostream>
using namespace std;

class Node
{
public:
    int data;
    Node* next;
    Node* prev;

    Node(int value)
    {
        data = value;
        next = NULL;
        prev = NULL;
    }
};

class DoublyLinkedList
{
private:
    Node* head;
    Node* tail;

    void insertBeginning(int value)
    {
        Node* newNode = new Node(value);

        if (head == NULL)
        {
            head = tail = newNode;
            return;
        }

        newNode->next = head;
        head->prev = newNode;
        head = newNode;
    }

    void insertEnd(Node* current, int value)
    {
        if (head == NULL)
        {
            head = tail = new Node(value);
            return;
        }

        if (current->next == NULL)
        {
            Node* newNode = new Node(value);
            current->next = newNode;
            newNode->prev = current;
            tail = newNode;
            return;
        }

        insertEnd(current->next, value);
    }

    void insertPosition(Node* current, int value, int pos)
    {
        if (pos < 1)
        {
            cout << "Invalid position!" << endl;
            return;
        }

        if (pos == 1)
        {
            insertBeginning(value);
            return;
        }

        if (current == NULL)
        {
            cout << "Invalid position!" << endl;
            return;
        }

        if (pos == 2)
        {
            Node* newNode = new Node(value);

            newNode->next = current->next;
            newNode->prev = current;

            if (current->next != NULL)
                current->next->prev = newNode;
            else
                tail = newNode;

            current->next = newNode;
            return;
        }

        insertPosition(current->next, value, pos - 1);
    }

    void deleteValue(Node* current, int value)
    {
        if (current == NULL)
        {
            cout << "Value not found!" << endl;
            return;
        }

        if (current->data == value)
        {
            removeNode(current);
            cout << "Value deleted successfully." << endl;
            return;
        }

        deleteValue(current->next, value);
    }

    void deletePosition(Node* current, int pos)
    {
        if (current == NULL || pos < 1)
        {
            cout << "Invalid position!" << endl;
            return;
        }

        if (pos == 1)
        {
            removeNode(current);
            cout << "Node deleted successfully." << endl;
            return;
        }

        deletePosition(current->next, pos - 1);
    }

    void removeNode(Node* current)
    {
        if (current->prev != NULL)
            current->prev->next = current->next;
        else
            head = current->next;

        if (current->next != NULL)
            current->next->prev = current->prev;
        else
            tail = current->prev;

        delete current;
    }

    int searchRecursive(Node* current, int value, int pos)
    {
        if (current == NULL)
            return -1;

        if (current->data == value)
            return pos;

        return searchRecursive(current->next, value, pos + 1);
    }

    void printForward(Node* current)
    {
        if (current == NULL)
            return;

        cout << current->data << " ";
        printForward(current->next);
    }

    void printReverse(Node* current)
    {
        if (current == NULL)
            return;

        cout << current->data << " ";
        printReverse(current->prev);
    }

    bool checkPalindrome(Node* front, Node* rear)
    {
        if (front == NULL || rear == NULL)
            return true;

        if (front == rear || front->next == rear)
            return true;

        if (front->data != rear->data)
            return false;

        return checkPalindrome(front->next, rear->prev);
    }

    void clearList(Node* current)
    {
        if (current == NULL)
            return;

        Node* nextNode = current->next;
        delete current;
        clearList(nextNode);
    }

public:
    DoublyLinkedList()
    {
        head = NULL;
        tail = NULL;
    }

    void insertAtBeginning(int value)
    {
        insertBeginning(value);

        cout << "After insertion: ";
        displayForward();
    }

    void insertAtEnd(int value)
    {
        insertEnd(head, value);

        cout << "After insertion: ";
        displayForward();
    }

    void insertAtPosition(int value, int pos)
    {
        insertPosition(head, value, pos);

        cout << "After insertion: ";
        displayForward();
    }

    void deleteByValue(int value)
    {
        if (searchRecursive(head, value, 1) == -1)
        {
            cout << "Value not found!" << endl;
            return;
        }

        deleteValue(head, value);

        cout << "After deletion: ";
        displayForward();
    }

    void deleteAtPosition(int pos)
    {
        if (pos < 1 || searchPosition(head, pos) == false)
        {
            cout << "Invalid position!" << endl;
            return;
        }

        deletePosition(head, pos);

        cout << "After deletion: ";
        displayForward();
    }

    bool searchPosition(Node* current, int pos)
    {
        if (current == NULL)
            return false;

        if (pos == 1)
            return true;

        return searchPosition(current->next, pos - 1);
    }

    void search(int value)
    {
        int result = searchRecursive(head, value, 1);

        if (result == -1)
            cout << "Value not found!" << endl;
        else
            cout << "Value found at position: "
            << result << endl;
    }

    void displayForward()
    {
        if (head == NULL)
        {
            cout << "List is empty." << endl;
            return;
        }

        printForward(head);
        cout << endl;
    }

    void displayReverse()
    {
        if (tail == NULL)
        {
            cout << "List is empty." << endl;
            return;
        }

        printReverse(tail);
        cout << endl;
    }

    void palindrome()
    {
        if (checkPalindrome(head, tail))
            cout << "Doubly Linked List is Palindrome." << endl;
        else
            cout << "Doubly Linked List is NOT Palindrome." << endl;
    }

    ~DoublyLinkedList()
    {
        clearList(head);
    }
};

int main()
{
    DoublyLinkedList list;

    cout << "--- INSERTION ---" << endl;

    list.insertAtBeginning(10);
    list.insertAtBeginning(20);
    list.insertAtEnd(30);
    list.insertAtEnd(20);
    list.insertAtPosition(10, 5);

    cout << "\n--- FORWARD TRAVERSAL ---" << endl;
    list.displayForward();

    cout << "\n--- REVERSE TRAVERSAL ---" << endl;
    list.displayReverse();

    cout << "\n--- SEARCHING ---" << endl;
    list.search(30);
    list.search(100);

    cout << "\n--- PALINDROME CHECK ---" << endl;
    list.palindrome();

    cout << "\n--- DELETION BY VALUE ---" << endl;
    list.deleteByValue(30);

    cout << "\n--- DELETION BY POSITION ---" << endl;
    list.deleteAtPosition(2);

    cout << "\n--- FINAL LIST ---" << endl;
    list.displayForward();

    return 0;
}

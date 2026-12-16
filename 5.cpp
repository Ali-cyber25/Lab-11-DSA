#include <iostream>
using namespace std;

class Node
{
public:
    int data;
    Node* next;

    Node(int value)
    {
        data = value;
        next = NULL;
    }
};

class LinkedList
{
private:
    Node* head;

    Node* insertBeginning(Node* h, int value)
    {
        Node* newNode = new Node(value);
        newNode->next = h;
        return newNode;
    }

    Node* insertEnd(Node* h, int value)
    {
        if (h == NULL)
        {
            return new Node(value);
        }

        h->next = insertEnd(h->next, value);
        return h;
    }

    Node* insertPosition(Node* h, int value, int pos)
    {
        if (pos < 1)
        {
            cout << "Invalid position!" << endl;
            return h;
        }

        if (pos == 1)
        {
            Node* newNode = new Node(value);
            newNode->next = h;
            return newNode;
        }

        if (h == NULL)
        {
            cout << "Invalid position!" << endl;
            return h;
        }

        h->next = insertPosition(h->next, value, pos - 1);
        return h;
    }

    Node* deleteValue(Node* h, int value)
    {
        if (h == NULL)
        {
            return NULL;
        }

        if (h->data == value)
        {
            Node* temp = h->next;
            delete h;
            cout << "Value deleted successfully." << endl;
            return temp;
        }

        h->next = deleteValue(h->next, value);
        return h;
    }

    Node* deletePosition(Node* h, int pos)
    {
        if (h == NULL || pos < 1)
        {
            cout << "Invalid position!" << endl;
            return h;
        }

        if (pos == 1)
        {
            Node* temp = h->next;
            delete h;
            cout << "Node deleted successfully." << endl;
            return temp;
        }

        h->next = deletePosition(h->next, pos - 1);
        return h;
    }

    int searchRecursive(Node* h, int value, int pos)
    {
        if (h == NULL)
        {
            return -1;
        }

        if (h->data == value)
        {
            return pos;
        }

        return searchRecursive(h->next, value, pos + 1);
    }

    void printRecursive(Node* h)
    {
        if (h == NULL)
        {
            return;
        }

        cout << h->data << " ";
        printRecursive(h->next);
    }

    void clearRecursive(Node* h)
    {
        if (h == NULL)
        {
            return;
        }

        clearRecursive(h->next);
        delete h;
    }

public:

    LinkedList()
    {
        head = NULL;
    }

    void insertAtBeginning(int value)
    {
        head = insertBeginning(head, value);
        cout << "Inserted at beginning: ";
        display();
    }

    void insertAtEnd(int value)
    {
        head = insertEnd(head, value);
        cout << "Inserted at end: ";
        display();
    }

    void insertAtPosition(int value, int pos)
    {
        head = insertPosition(head, value, pos);
        cout << "List after insertion: ";
        display();
    }

    void deleteByValue(int value)
    {
        int position = searchRecursive(head, value, 1);

        if (position == -1)
        {
            cout << "Value not found!" << endl;
            return;
        }

        head = deleteValue(head, value);
        cout << "List after deletion: ";
        display();
    }

    void deleteAtPosition(int pos)
    {
        if (pos < 1 || searchPosition(head, pos) == false)
        {
            cout << "Invalid position!" << endl;
            return;
        }

        head = deletePosition(head, pos);
        cout << "List after deletion: ";
        display();
    }

    bool searchPosition(Node* h, int pos)
    {
        if (h == NULL)
        {
            return false;
        }

        if (pos == 1)
        {
            return true;
        }

        return searchPosition(h->next, pos - 1);
    }

    void search(int value)
    {
        int result = searchRecursive(head, value, 1);

        if (result == -1)
        {
            cout << "Value not found!" << endl;
        }
        else
        {
            cout << "Value found at position: "
                << result << endl;
        }
    }

    void display()
    {
        if (head == NULL)
        {
            cout << "List is empty." << endl;
            return;
        }

        printRecursive(head);
        cout << endl;
    }

    ~LinkedList()
    {
        clearRecursive(head);
    }
};

int main()
{
    LinkedList list;

    cout << "--- INSERTION ---" << endl;

    list.insertAtBeginning(10);
    list.insertAtBeginning(20);
    list.insertAtEnd(30);
    list.insertAtEnd(40);
    list.insertAtPosition(25, 3);

    cout << "\n--- DELETION ---" << endl;

    list.deleteByValue(30);
    list.deleteAtPosition(2);

    cout << "\n--- SEARCHING ---" << endl;

    list.search(40);
    list.search(100);

    cout << "\n--- TRAVERSAL ---" << endl;

    cout << "Final Linked List: ";
    list.display();

    return 0;
}

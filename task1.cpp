
#include <iostream>
#include <string>
using namespace std;

struct Node
{
    int appNo;
    string name;
    Node* next;
};

Node* table[10];

void initialize()
{
    for (int i = 0; i < 10; i++)
        table[i] = NULL;
}

int hashFunction(int key)
{
    return key % 10;
}

void insert(int key, string name)
{
    int index = hashFunction(key);

    Node* temp = table[index];

    
    while (temp != NULL)
    {
        if (temp->appNo == key)
        {
            cout << "Duplicate application number "
                 << key << ". Insertion rejected.\n";
            return;
        }

        temp = temp->next;
    }

    Node* newNode = new Node;
    newNode->appNo = key;
    newNode->name = name;
    newNode->next = NULL;

    if (table[index] == NULL)
    {
        table[index] = newNode;
    }
    else
    {
        temp = table[index];

        while (temp->next != NULL)
            temp = temp->next;

        temp->next = newNode;
    }

    cout << "Application " << key
         << " inserted at index " << index << ".\n";
}

void search(int key)
{
    int index = hashFunction(key);
    Node* temp = table[index];

    while (temp != NULL)
    {
        if (temp->appNo == key)
        {
            cout << "Application Found!\n";
            cout << "Application No: " << temp->appNo << endl;
            cout << "Student Name: " << temp->name << endl;
            return;
        }

        temp = temp->next;
    }

    cout << "Application " << key << " not found.\n";
}

void removeApplication(int key)
{
    int index = hashFunction(key);

    Node* current = table[index];
    Node* previous = NULL;

    while (current != NULL)
    {
        if (current->appNo == key)
        {
            if (previous == NULL)
            {
               
                table[index] = current->next;
            }
            else
            {
                
                previous->next = current->next;
            }

            delete current;

            cout << "Application " << key
                 << " deleted successfully.\n";
            return;
        }

        previous = current;
        current = current->next;
    }

    cout << "Application " << key << " not found.\n";
}

void display()
{
    cout << "\n========== FINAL HASH TABLE ==========\n";

    for (int i = 0; i < 10; i++)
    {
        cout << "Index " << i << ": ";

        Node* temp = table[i];

        if (temp == NULL)
            cout << "EMPTY";

        while (temp != NULL)
        {
            cout << "[" << temp->appNo
                 << ", " << temp->name << "]";

            if (temp->next != NULL)
                cout << " -> ";

            temp = temp->next;
        }

        cout << endl;
    }
}

int main()
{
    initialize();

    
    insert(27, "Ali");
    insert(37, "Sara");
    insert(17, "Ahmed");
    insert(42, "Hina");
    insert(52, "Zain");
    insert(62, "Ayesha");
    insert(34, "Usman");
    insert(44, "Fatima");
    insert(54, "Hamza");
    insert(24, "Maryam");

  
    cout << "\nINITIAL SEARCHES\n";

    search(62);
    search(72);

    
    cout << "\nDELETION OPERATIONS\n";

    removeApplication(27);
    removeApplication(54);

    
    insert(47, "Daniyal");

   
    cout << "\nSEARCH AFTER MODIFICATIONS\n";

    search(37);
    search(54);
    search(47);

  
    display();

    return 0;
}


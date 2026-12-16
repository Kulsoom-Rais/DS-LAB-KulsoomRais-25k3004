
#include <iostream>
using namespace std;

const int SIZE = 13;

const int EMPTY = 0;
const int OCCUPIED = 1;
const int DELETED = 2;

struct Record
{
    int id;
    int status;
};

Record table[SIZE];

int totalCollisions = 0;

void initialize()
{
    for (int i = 0; i < SIZE; i++)
    {
        table[i].id = -1;
        table[i].status = EMPTY;
    }
}

int hash1(int key)
{
    return key % SIZE;
}

int hash2(int key)
{
    return 7 - (key % 7);
}

int hashFunction(int key, int i)
{
    return (hash1(key) + i * hash2(key)) % SIZE;
}

int search(int key)
{
    for (int i = 0; i < SIZE; i++)
    {
        int index = hashFunction(key, i);

        if (table[index].status == EMPTY)
            return -1;

        if (table[index].status == OCCUPIED &&
            table[index].id == key)
        {
            return index;
        }
    }

    return -1;
}

void insert(int key)
{
    int firstDeleted = -1;
    int collisions = 0;

    for (int i = 0; i < SIZE; i++)
    {
        int index = hashFunction(key, i);

        if (table[index].status == OCCUPIED)
        {
            if (table[index].id == key)
            {
                cout << "Duplicate patient ID "
                     << key << ". Insertion rejected.\n";
                return;
            }

            collisions++;
        }
        else if (table[index].status == DELETED)
        {
            if (firstDeleted == -1)
                firstDeleted = index;
        }
        else if (table[index].status == EMPTY)
        {
            if (firstDeleted != -1)
                index = firstDeleted;

            table[index].id = key;
            table[index].status = OCCUPIED;

            totalCollisions += collisions;

            cout << "Patient " << key
                 << " inserted at index " << index << ".\n";
            return;
        }
    }

    if (firstDeleted != -1)
    {
        table[firstDeleted].id = key;
        table[firstDeleted].status = OCCUPIED;

        totalCollisions += collisions;

        cout << "Patient " << key
             << " inserted at index " << firstDeleted << ".\n";
    }
    else
    {
        cout << "No available position for patient "
             << key << ".\n";
    }
}

void removePatient(int key)
{
    int index = search(key);

    if (index == -1)
    {
        cout << "Patient " << key
             << " not found for deletion.\n";
        return;
    }

    table[index].status = DELETED;
    table[index].id = -1;

    cout << "Patient " << key
         << " deleted successfully.\n";
}

void searchPatient(int key)
{
    int index = search(key);

    if (index != -1)
    {
        cout << "Patient " << key
             << " found at index " << index << ".\n";
    }
    else
    {
        cout << "Patient " << key << " not found.\n";
    }
}

void display()
{
    cout << "\n========== FINAL HASH TABLE ==========\n";

    for (int i = 0; i < SIZE; i++)
    {
        cout << "Index " << i << ": ";

        if (table[i].status == EMPTY)
            cout << "EMPTY";
        else if (table[i].status == DELETED)
            cout << "DELETED";
        else
            cout << table[i].id << " (OCCUPIED)";

        cout << endl;
    }

    cout << "\nTotal Collisions: "
         << totalCollisions << endl;
}

int main()
{
    initialize();

    
    insert(18);
    insert(31);
    insert(44);
    insert(57);
    insert(70);
    insert(83);
    insert(96);
    insert(109);

   
    cout << "\nINITIAL SEARCHES\n";

    searchPatient(83);
    searchPatient(120);

   
    cout << "\nDELETION\n";

    removePatient(44);

    
    cout << "\nNEW PATIENT REGISTRATION\n";

    insert(135);

    
    cout << "\nSEARCH AFTER INSERTION\n";

    searchPatient(135);
    searchPatient(44);

    
    insert(148);

    
    insert(83);

   
    removePatient(57);

    
    display();

    return 0;
}



#include <iostream>
using namespace std;

const int SIZE = 11;

const int EMPTY = 0;
const int OCCUPIED = 1;
const int DELETED = 2;

struct Record
{
    int code;
    int status;
};

Record table[SIZE];

void initialize()
{
    for (int i = 0; i < SIZE; i++)
    {
        table[i].code = -1;
        table[i].status = EMPTY;
    }
}

int hashFunction(int key, int i)
{
    return (key % SIZE + i * i) % SIZE;
}

int search(int key)
{
    for (int i = 0; i < SIZE; i++)
    {
        int index = hashFunction(key, i);

        if (table[index].status == EMPTY)
            return -1;

        if (table[index].status == OCCUPIED &&
            table[index].code == key)
        {
            return index;
        }
    }

    return -1;
}

void insert(int key)
{
    int firstDeleted = -1;

    for (int i = 0; i < SIZE; i++)
    {
        int index = hashFunction(key, i);

        if (table[index].status == OCCUPIED)
        {
            if (table[index].code == key)
            {
                cout << "Duplicate transaction code "
                     << key << ". Insertion rejected.\n";
                return;
            }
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

            table[index].code = key;
            table[index].status = OCCUPIED;

            cout << "Transaction " << key
                 << " inserted at index " << index << ".\n";
            return;
        }
    }

    if (firstDeleted != -1)
    {
        table[firstDeleted].code = key;
        table[firstDeleted].status = OCCUPIED;

        cout << "Transaction " << key
             << " inserted at index " << firstDeleted << ".\n";
    }
    else
    {
        cout << "No available position for transaction "
             << key << ".\n";
    }
}

void removeTransaction(int key)
{
    int index = search(key);

    if (index == -1)
    {
        cout << "Transaction " << key
             << " not found for deletion.\n";
        return;
    }

    table[index].status = DELETED;
    table[index].code = -1;

    cout << "Transaction " << key
         << " deleted successfully.\n";
}

void searchTransaction(int key)
{
    int index = search(key);

    if (index != -1)
    {
        cout << "Transaction " << key
             << " found at index " << index << ".\n";
    }
    else
    {
        cout << "Transaction " << key << " not found.\n";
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
            cout << table[i].code << " (OCCUPIED)";

        cout << endl;
    }
}

int main()
{
    initialize();

    
    insert(22);
    insert(33);
    insert(44);
    insert(55);
    insert(66);
    insert(77);

    
    cout << "\nINITIAL SEARCHES\n";

    searchTransaction(55);
    searchTransaction(77);

    
    cout << "\nDELETION\n";

    removeTransaction(33);

    
    searchTransaction(66);

   
    cout << "\nNEW TRANSACTIONS\n";

    insert(88);

    
    insert(55);

    
    removeTransaction(44);

   
    insert(99);

 
    display();

    return 0;
}


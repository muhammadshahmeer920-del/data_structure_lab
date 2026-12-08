#include <iostream>
#include <string>
using namespace std;

class Book {
public:
    int id;
    string title;
    string author;
    Book* next;

    Book(int id, string title, string author) : id(id), title(title), author(author), next(nullptr) {}
};

class HashTable {
private:
    static const int SIZE = 10;
    Book* table[SIZE];

    int hashFunction(int id) {
        return id % SIZE;
    }

    Book* find(int id) {
        Book* temp = table[hashFunction(id)];
        while (temp != nullptr && temp->id != id) {
            temp = temp->next;
        }
        return temp;
    }

    void print(Book* temp) {
        cout << "[" << temp->id << ", " << temp->title << ", " << temp->author << "]";
    }

public:
    HashTable() {
        for (int i = 0; i < SIZE; i++) {
            table[i] = nullptr;
        }
    }

    ~HashTable() {
        for (int i = 0; i < SIZE; i++) {
            while (table[i] != nullptr) {
                Book* temp = table[i];
                table[i] = temp->next;
                delete temp;
            }
        }
    }

    void insert(int id, string title, string author) {
        if (find(id) != nullptr) {
            cout << "Book ID " << id << " already exists" << endl;
            return;
        }
        Book* node = new Book(id, title, author);
        int index = hashFunction(id);
        if (table[index] == nullptr) {
            table[index] = node;
            return;
        }
        Book* temp = table[index];
        while (temp->next != nullptr) {
            temp = temp->next;
        }
        temp->next = node;
    }

    void search(int id) {
        Book* temp = find(id);
        if (temp == nullptr) {
            cout << "Book ID " << id << " not found" << endl;
            return;
        }
        cout << "Found at index " << hashFunction(id) << ": ";
        print(temp);
        cout << endl;
    }

    void remove(int id) {
        int index = hashFunction(id);
        Book* temp = table[index];
        Book* prev = nullptr;
        while (temp != nullptr && temp->id != id) {
            prev = temp;
            temp = temp->next;
        }
        if (temp == nullptr) {
            cout << "Book ID " << id << " not found" << endl;
            return;
        }
        if (prev == nullptr) {
            table[index] = temp->next;
        } else {
            prev->next = temp->next;
        }
        delete temp;
        cout << "Book ID " << id << " deleted" << endl;
    }

    void update(int id, string title, string author) {
        Book* temp = find(id);
        if (temp == nullptr) {
            cout << "Book ID " << id << " not found" << endl;
            return;
        }
        temp->title = title;
        temp->author = author;
        cout << "Book ID " << id << " updated" << endl;
    }

    void display() {
        cout << "\n----- Book Hash Table -----" << endl;
        for (int i = 0; i < SIZE; i++) {
            cout << "Index " << i << ": ";
            Book* temp = table[i];
            while (temp != nullptr) {
                print(temp);
                cout << " -> ";
                temp = temp->next;
            }
            cout << "NULL";
            cout << endl;
        }
        cout << endl;
    }
};

int main() {
    HashTable table;

    table.insert(201, "C++ Primer", "Lippman");
    table.insert(211, "Clean Code", "Martin");
    table.insert(221, "Algorithms", "Sedgewick");
    table.insert(202, "Operating Systems", "Silberschatz");
    table.insert(212, "Computer Networks", "Tanenbaum");
    table.insert(222, "Database Systems", "Elmasri");
    table.insert(203, "Artificial Intelligence", "Russell");

    cout << "After inserting initial records:";
    table.display();

    cout << "Inserting Book ID 231";
    table.insert(231, "Data Structures", "Weiss");
    table.display();

    table.search(212);
    table.search(999);
    table.display();

    table.remove(221);
    table.display();

    table.update(212, "Modern Networks", "Tanenbaum");
    table.display();

    return 0;
}

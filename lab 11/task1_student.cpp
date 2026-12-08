#include <iostream>
#include <string>
using namespace std;

class Student {
public:
    int id;
    string name;
    string department;
    Student* next;

    Student(int id, string name, string department) : id(id), name(name), department(department), next(nullptr) {}
};

class HashTable {
private:
    static const int SIZE = 10;
    Student* table[SIZE];

    int hashFunction(int id) {
        return id % SIZE;
    }

    Student* find(int id) {
        Student* temp = table[hashFunction(id)];
        while (temp != nullptr && temp->id != id) {
            temp = temp->next;
        }
        return temp;
    }

    void print(Student* temp) {
        cout << "[" << temp->id << ", " << temp->name << ", " << temp->department << "]";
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
                Student* temp = table[i];
                table[i] = temp->next;
                delete temp;
            }
        }
    }

    void insert(int id, string name, string department) {
        if (find(id) != nullptr) {
            cout << "Student ID " << id << " already exists" << endl;
            return;
        }
        Student* node = new Student(id, name, department);
        int index = hashFunction(id);
        if (table[index] == nullptr) {
            table[index] = node;
            return;
        }
        Student* temp = table[index];
        while (temp->next != nullptr) {
            temp = temp->next;
        }
        temp->next = node;
    }

    void search(int id) {
        Student* temp = find(id);
        if (temp == nullptr) {
            cout << "Student ID " << id << " not found" << endl;
            return;
        }
        cout << "Found at index " << hashFunction(id) << ": ";
        print(temp);
        cout << endl;
    }

    void remove(int id) {
        int index = hashFunction(id);
        Student* temp = table[index];
        Student* prev = nullptr;
        while (temp != nullptr && temp->id != id) {
            prev = temp;
            temp = temp->next;
        }
        if (temp == nullptr) {
            cout << "Student ID " << id << " not found" << endl;
            return;
        }
        if (prev == nullptr) {
            table[index] = temp->next;
        } else {
            prev->next = temp->next;
        }
        delete temp;
        cout << "Student ID " << id << " deleted" << endl;
    }

    void update(int id, string name, string department) {
        Student* temp = find(id);
        if (temp == nullptr) {
            cout << "Student ID " << id << " not found" << endl;
            return;
        }
        temp->name = name;
        temp->department = department;
        cout << "Student ID " << id << " updated" << endl;
    }

    void display() {
        cout << "\n----- Student Hash Table -----" << endl;
        for (int i = 0; i < SIZE; i++) {
            cout << "Index " << i << ": ";
            Student* temp = table[i];
            int count = 0;
            while (temp != nullptr) {
                print(temp);
                cout << " -> ";
                count++;
                temp = temp->next;
            }
            cout << "NULL";
            cout << " | Total: " << count;
            cout << endl;
        }
        cout << endl;
    }
};

int main() {
    HashTable table;

    table.insert(105, "Ali", "BSDS");
    table.insert(115, "Sara", "BSAI");
    table.insert(125, "Ahmed", "BSDS");
    table.insert(135, "Hina", "BSAI");
    table.insert(106, "Usman", "BSDS");
    table.insert(116, "Ayesha", "BSAI");
    table.insert(126, "Bilal", "BSDS");

    cout << "After inserting initial records:";
    table.display();

    cout << "Inserting Student ID 145";
    table.insert(145, "Zain", "BSAI");
    table.display();

    table.search(115);
    table.search(999);
    table.display();

    table.remove(125);
    table.display();

    table.update(115, "Sara Khan", "BSDS");
    table.display();

    return 0;
}

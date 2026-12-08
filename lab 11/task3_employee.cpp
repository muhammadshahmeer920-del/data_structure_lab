#include <iostream>
#include <string>
using namespace std;

class Employee {
public:
    int id;
    string name;
    double salary;
    Employee* next;

    Employee(int id, string name, double salary) : id(id), name(name), salary(salary), next(nullptr) {}
};

class HashTable {
private:
    static const int SIZE = 10;
    Employee* table[SIZE];

    int hashFunction(int id) {
        return id % SIZE;
    }

    Employee* find(int id) {
        Employee* temp = table[hashFunction(id)];
        while (temp != nullptr && temp->id != id) {
            temp = temp->next;
        }
        return temp;
    }

    void print(Employee* temp) {
        cout << "[" << temp->id << ", " << temp->name << ", " << temp->salary << "]";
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
                Employee* temp = table[i];
                table[i] = temp->next;
                delete temp;
            }
        }
    }

    void insert(int id, string name, double salary) {
        if (find(id) != nullptr) {
            cout << "Employee ID " << id << " already exists" << endl;
            return;
        }
        Employee* node = new Employee(id, name, salary);
        int index = hashFunction(id);
        if (table[index] == nullptr) {
            table[index] = node;
            return;
        }
        Employee* temp = table[index];
        while (temp->next != nullptr) {
            temp = temp->next;
        }
        temp->next = node;
    }

    void search(int id) {
        Employee* temp = find(id);
        if (temp == nullptr) {
            cout << "Employee ID " << id << " not found" << endl;
            return;
        }
        cout << "Found at index " << hashFunction(id) << ": ";
        print(temp);
        cout << endl;
    }

    void remove(int id) {
        int index = hashFunction(id);
        Employee* temp = table[index];
        Employee* prev = nullptr;
        while (temp != nullptr && temp->id != id) {
            prev = temp;
            temp = temp->next;
        }
        if (temp == nullptr) {
            cout << "Employee ID " << id << " not found" << endl;
            return;
        }
        if (prev == nullptr) {
            table[index] = temp->next;
        } else {
            prev->next = temp->next;
        }
        delete temp;
        cout << "Employee ID " << id << " deleted" << endl;
    }

    void update(int id, string name, double salary) {
        Employee* temp = find(id);
        if (temp == nullptr) {
            cout << "Employee ID " << id << " not found" << endl;
            return;
        }
        temp->name = name;
        temp->salary = salary;
        cout << "Employee ID " << id << " updated" << endl;
    }

    void display() {
        cout << "\n----- Employee Hash Table -----" << endl;
        for (int i = 0; i < SIZE; i++) {
            cout << "Index " << i << ": ";
            Employee* temp = table[i];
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

    table.insert(301, "Ali", 50000);
    table.insert(311, "Sara", 60000);
    table.insert(321, "Ahmed", 55000);
    table.insert(302, "Hina", 70000);
    table.insert(312, "Usman", 65000);
    table.insert(322, "Ayesha", 72000);

    cout << "After inserting initial records:";
    table.display();

    cout << "Inserting Employee ID 303";
    table.insert(303, "Bilal", 58000);
    table.display();

    table.search(311);
    table.search(999);
    table.display();

    table.remove(321);
    table.display();

    table.update(311, "Sara Khan", 75000);
    table.display();

    return 0;
}

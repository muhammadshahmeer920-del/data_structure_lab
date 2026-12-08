#include <iostream>
#include <string>
using namespace std;

class Patient {
public:
    int id;
    string name;
    int age;
    string doctor;
    Patient* next;

    Patient(int id, string name, int age, string doctor) : id(id), name(name), age(age), doctor(doctor), next(nullptr) {}
};

class HashTable {
private:
    static const int SIZE = 10;
    Patient* table[SIZE];

    int hashFunction(int id) {
        return id % SIZE;
    }

    Patient* find(int id) {
        Patient* temp = table[hashFunction(id)];
        while (temp != nullptr && temp->id != id) {
            temp = temp->next;
        }
        return temp;
    }

    void print(Patient* temp) {
        cout << "[" << temp->id << ", " << temp->name << ", " << temp->age << ", " << temp->doctor << "]";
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
                Patient* temp = table[i];
                table[i] = temp->next;
                delete temp;
            }
        }
    }

    void insert(int id, string name, int age, string doctor) {
        if (find(id) != nullptr) {
            cout << "Patient ID " << id << " already exists" << endl;
            return;
        }
        Patient* node = new Patient(id, name, age, doctor);
        int index = hashFunction(id);
        if (table[index] == nullptr) {
            table[index] = node;
            return;
        }
        Patient* temp = table[index];
        while (temp->next != nullptr) {
            temp = temp->next;
        }
        temp->next = node;
    }

    void search(int id) {
        Patient* temp = find(id);
        if (temp == nullptr) {
            cout << "Patient ID " << id << " not found" << endl;
            return;
        }
        cout << "Found at index " << hashFunction(id) << ": ";
        print(temp);
        cout << endl;
    }

    void remove(int id) {
        int index = hashFunction(id);
        Patient* temp = table[index];
        Patient* prev = nullptr;
        while (temp != nullptr && temp->id != id) {
            prev = temp;
            temp = temp->next;
        }
        if (temp == nullptr) {
            cout << "Patient ID " << id << " not found" << endl;
            return;
        }
        if (prev == nullptr) {
            table[index] = temp->next;
        } else {
            prev->next = temp->next;
        }
        delete temp;
        cout << "Patient ID " << id << " deleted" << endl;
    }

    void update(int id, string name, int age, string doctor) {
        Patient* temp = find(id);
        if (temp == nullptr) {
            cout << "Patient ID " << id << " not found" << endl;
            return;
        }
        temp->name = name;
        temp->age = age;
        temp->doctor = doctor;
        cout << "Patient ID " << id << " updated" << endl;
    }

    void display() {
        cout << "\n----- Patient Hash Table -----" << endl;
        for (int i = 0; i < SIZE; i++) {
            cout << "Index " << i << ": ";
            Patient* temp = table[i];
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

    table.insert(401, "Ali", 25, "Dr. Khan");
    table.insert(411, "Sara", 30, "Dr. Ahmed");
    table.insert(421, "Ahmed", 45, "Dr. Fatima");
    table.insert(402, "Hina", 22, "Dr. Khan");
    table.insert(412, "Usman", 50, "Dr. Raza");
    table.insert(422, "Ayesha", 35, "Dr. Ahmed");
    table.insert(403, "Bilal", 60, "Dr. Fatima");

    cout << "After inserting initial records:";
    table.display();

    cout << "Inserting Patient ID 413";
    table.insert(413, "Zain", 28, "Dr. Raza");
    table.display();

    table.search(411);
    table.search(999);
    table.display();

    table.remove(421);
    table.display();

    table.update(411, "Sara Khan", 31, "Dr. Raza");
    table.display();

    return 0;
}

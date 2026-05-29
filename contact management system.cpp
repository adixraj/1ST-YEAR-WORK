#include <iostream>
#include <vector>
#include <fstream>
using namespace std;

class Contact {
protected:
    string name, phone;

public:
    Contact(string n = "", string p = "") {
        name = n;
        phone = p;
    }

    virtual void display() = 0; // pure virtual

    void setName(string n) { name = n; }
    void setPhone(string p) { phone = p; }

    string getName() { return name; }
    string getPhone() { return phone; }

    virtual string getData() {
        return name + " " + phone;
    }
};

class PersonalContact : public Contact {
    string relation;

public:
    PersonalContact(string n, string p, string r) : Contact(n, p) {
        relation = r;
    }

    void display() override {
        cout << "Name: " << name << ", Phone: " << phone << ", Relation: " << relation << endl;
    }

    void setRelation(string r) { relation = r; }

    string getData() override {
        return name + " " + phone + " " + relation;
    }
};


class ContactManager {
    vector<PersonalContact> contacts;

public:
    void addContact() {
        string name, phone, relation;
        cout << "Enter name: "; cin >> name;
        cout << "Enter phone: "; cin >> phone;
        cout << "Enter relation: "; cin >> relation;

        contacts.push_back(PersonalContact(name, phone, relation));
        cout << "Added!\n";
    }

    void displayContacts() {
        if (contacts.empty()) {
            cout << "No contacts!\n";
            return;
        }

        for (int i = 0; i < contacts.size(); i++) {
            cout << i + 1 << ". ";
            contacts[i].display();
        }
    }

    void deleteContact() {
        int i;
        cout << "Enter number: "; cin >> i;

        if (i < 1 || i > contacts.size()) {
            cout << "Invalid!\n";
            return;
        }

        contacts.erase(contacts.begin() + i - 1);
        cout << "Deleted!\n";
    }

    void editContact() {
        int i;
        cout << "Enter number: "; cin >> i;

        if (i < 1 || i > contacts.size()) {
            cout << "Invalid!\n";
            return;
        }

        string name, phone, relation;
        cout << "New name: "; cin >> name;
        cout << "New phone: "; cin >> phone;
        cout << "New relation: "; cin >> relation;

        contacts[i - 1].setName(name);
        contacts[i - 1].setPhone(phone);
        contacts[i - 1].setRelation(relation);

        cout << "Updated!\n";
    }

    // Function Overloading
    void renameContact(int i, string newName) {
        if (i >= 0 && i < contacts.size())
            contacts[i].setName(newName);
    }

    void renameContact() {
        int i;
        string newName;
        cout << "Enter number: "; cin >> i;
        cout << "New name: "; cin >> newName;

        renameContact(i - 1, newName);
        cout << "Renamed!\n";
    }

    void saveToFile() {
        ofstream file("contacts.txt");
        for (auto &c : contacts)
            file << c.getData() << endl;

        file.close();
        cout << "Saved!\n";
    }
};

// MAIN
int main() {
    ContactManager cm;
    int ch;

    do {
        cout << "\n1.Add 2.View 3.Delete 4.Edit 5.Rename 6.Save 7.Exit\n";
        cin >> ch;

        switch (ch) {
            case 1: cm.addContact(); break;
            case 2: cm.displayContacts(); break;
            case 3: cm.deleteContact(); break;
            case 4: cm.editContact(); break;
            case 5: cm.renameContact(); break;
            case 6: cm.saveToFile(); break;
        }

    } while (ch != 7);

    return 0;
}

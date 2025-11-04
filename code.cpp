#include <iostream>
#include <vector>
#include <string>
using namespace std;

class Person {
protected:
    string name;
    int age;
    string gender;
public:
    Person(string n, int a, string g) : name(n), age(a), gender(g) {}
    virtual void showDetails() {
        cout << "Name: " << name << ", Age: " << age << ", Gender: " << gender << endl;
    }
    virtual ~Person() {}
};

class Patient : public Person {
    string patientID;
    string disease;
public:
    Patient(string n, int a, string g, string id, string dis) : Person(n, a, g), patientID(id), disease(dis) {}
    void showDetails() override {
        cout << "Patient ID: " << patientID << endl;
        Person::showDetails();
        cout << "Disease: " << disease << endl;
    }
    string getID() { return patientID; }
};

class Doctor : public Person {
    string specialization;
public:
    Doctor(string n, int a, string g, string s) : Person(n, a, g), specialization(s) {}
    void showDetails() override {
        Person::showDetails();
        cout << "Specialization: " << specialization << endl;
    }
    string getName() { return name; }
};

class Appointment {
    Patient* patient;
    Doctor* doctor;
    string date;
public:
    Appointment(Patient* p, Doctor* d, string dt) : patient(p), doctor(d), date(dt) {}
    void showDetails() {
        cout << "Appointment Date: " << date << endl;
        cout << "Patient Details:" << endl;
        patient->showDetails();
        cout << "Doctor Details:" << endl;
        doctor->showDetails();
    }
};

int main() {
    vector<Patient*> patients;
    vector<Doctor*> doctors;
    vector<Appointment*> appointments;
    int choice;

    while (true) {
        cout << "\n--- Patient Management System ---\n";
        cout << "1. Add Patient\n2. Add Doctor\n3. Create Appointment\n4. View Patients\n5. View Doctors\n6. View Appointments\n7. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;
        cin.ignore();

        if (choice == 1) {
            string name, gender, id, disease;
            int age;
            cout << "Enter patient name: "; getline(cin, name);
            cout << "Enter age: "; cin >> age; cin.ignore();
            cout << "Enter gender: "; getline(cin, gender);
            cout << "Enter patient ID: "; getline(cin, id);
            cout << "Enter disease: "; getline(cin, disease);
            patients.push_back(new Patient(name, age, gender, id, disease));
            cout << "Patient added.\n";
        }
        else if (choice == 2) {
            string name, gender, spec;
            int age;
            cout << "Enter doctor name: "; getline(cin, name);
            cout << "Enter age: "; cin >> age; cin.ignore();
            cout << "Enter gender: "; getline(cin, gender);
            cout << "Enter specialization: "; getline(cin, spec);
            doctors.push_back(new Doctor(name, age, gender, spec));
            cout << "Doctor added.\n";
        }
        else if (choice == 3) {
            if (patients.empty() || doctors.empty()) {
                cout << "Add patients and doctors first.\n";
                continue;
            }
            string pid, dname, date;
            cout << "Enter patient ID: "; getline(cin, pid);
            cout << "Enter doctor name: "; getline(cin, dname);
            cout << "Enter appointment date (YYYY-MM-DD): "; getline(cin, date);
            Patient* p = nullptr;
            Doctor* d = nullptr;
            for (auto x : patients) if (x->getID() == pid) p = x;
            for (auto y : doctors) if (y->getName() == dname) d = y;
            if (p && d) {
                appointments.push_back(new Appointment(p, d, date));
                cout << "Appointment created.\n";
            } else {
                cout << "Invalid patient ID or doctor name.\n";
            }
        }
        else if (choice == 4) {
            if (patients.empty()) cout << "No patients.\n";
            else for (auto p : patients) { p->showDetails(); cout << "------------------\n"; }
        }
        else if (choice == 5) {
            if (doctors.empty()) cout << "No doctors.\n";
            else for (auto d : doctors) { d->showDetails(); cout << "------------------\n"; }
        }
        else if (choice == 6) {
            if (appointments.empty()) cout << "No appointments.\n";
            else for (auto a : appointments) { a->showDetails(); cout << "------------------\n"; }
        }
        else if (choice == 7) {
            cout << "Exiting...\n";
            break;
        }
        else {
            cout << "Invalid choice.\n";
        }
    }
    for (auto p : patients) delete p;
    for (auto d : doctors) delete d;
    for (auto a : appointments) delete a;
    return 0;
}

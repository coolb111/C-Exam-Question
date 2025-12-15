#include <iostream>
#include <fstream>
#include <string>

using namespace std;

class Employee {
private:
    string name;
    int id;
    double salary;

public:
    Employee(string n, int i, double s) : name(n), id(i), salary(s) {}

    string getName() const { return name; }
    int getId() const { return id; }
    double getSalary() const { return salary; }

    void setSalary(double newSalary) { salary = newSalary; }
};


bool isValidEmployeeData(const string& name, int id, double salary) {
    if (name == "") {
        cout << "Error: name cannot be empty.\n";
        return false;
    }
    if (id <= 0) {
        cout << "Error: ID must be positive.\n";
        return false;
    }
    if (salary < 0) {
        cout << "Error: Salary cannot be negative.\n";
        return false;
    }
    return true;
}


void saveToFile(const Employee employees[], int size, const string& filename) {
    ofstream file;
    file.open(filename);
    if (!file.is_open()) {
        cout << "Error opening file.\n";
    }
    else {
        for (int i = 0; i < size; i++) {
            file << employees[i].getId() << " "
                << employees[i].getName() << " "
                << employees[i].getSalary() << "\n";
        }
    }
    file.close();
}


int main() {
    const int SIZE = 5;
    Employee employees[SIZE] = {
        Employee("", 0, 0),
        Employee("", 0, 0),
        Employee("", 0, 0),
        Employee("", 0, 0),
        Employee("", 0, 0)
    };

    int cnt = 0;

    while (cnt < 3) {
        string name;
        int id;
        double salary;

        cout << "\nEmployee " << cnt + 1 << ":\n";
        cout << "Name: ";
        getline(cin, name);
        cout << "ID: ";
        cin >> id;
        cout << "Salary: ";
        cin >> salary;

        cin.ignore(1000, '\n');

        if (isValidEmployeeData(name, id, salary)) {
            employees[cnt] = Employee(name, id, salary);
            cnt++;
        }
        else {
            cout << "Please try again.\n";
        }
    }

    cout << endl;

    for (int i = 0; i < cnt; i++) {
        cout << "ID: " << employees[i].getId()
            << ", Name: " << employees[i].getName()
            << ", Salary: " << employees[i].getSalary() << "\n";
    }

    saveToFile(employees, cnt, "employees.txt");

    return 0;
}
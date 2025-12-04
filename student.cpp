#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
using namespace std;

struct Student {
    int roll;
    string name;
    float marks;
};

vector<Student> students;
vector<string> actions;

void logAction(string msg) {
    actions.push_back(msg);
}

void addStudent() {
    Student s;
    cout << "\nEnter Roll Number: ";
    cin >> s.roll;
    cout << "Enter Name: ";
    cin.ignore();
    getline(cin, s.name);
    cout << "Enter Marks: ";
    cin >> s.marks;

    students.push_back(s);
    logAction("Added student: " + s.name);
    cout << "Record Added Successfully!\n";
}

void displayStudents() {
    cout << "\n--- Student Records ---\n";
    for (auto &s : students) {
        cout << "Roll: " << s.roll
             << " | Name: " << s.name
             << " | Marks: " << s.marks << endl;
    }
}

void searchStudent() {
    int r;
    cout << "\nEnter Roll Number to Search: ";
    cin >> r;

    for (auto &s : students) {
        if (s.roll == r) {
            cout << "\nRecord Found:\n";
            cout << "Roll: " << s.roll
                 << " | Name: " << s.name
                 << " | Marks: " << s.marks << endl;
            logAction("Searched student roll: " + to_string(r));
            return;
        }
    }
    cout << "Record Not Found!\n";
}

void updateStudent() {
    int r;
    cout << "\nEnter Roll Number to Update: ";
    cin >> r;

    for (auto &s : students) {
        if (s.roll == r) {
            cout << "\nEnter New Name: ";
            cin.ignore();
            getline(cin, s.name);
            cout << "Enter New Marks: ";
            cin >> s.marks;

            logAction("Updated student roll: " + to_string(r));
            cout << "Record Updated!\n";
            return;
        }
    }
    cout << "Record Not Found!\n";
}

void deleteStudent() {
    int r;
    cout << "\nEnter Roll Number to Delete: ";
    cin >> r;

    for (int i = 0; i < students.size(); i++) {
        if (students[i].roll == r) {
            logAction("Deleted student roll: " + to_string(r));
            students.erase(students.begin() + i);
            cout << "Record Deleted!\n";
            return;
        }
    }
    cout << "Record Not Found!\n";
}

void sortStudents() {
    int choice;
    cout << "\nSort By:\n1. Roll Number\n2. Name\n3. Marks\nChoose: ";
    cin >> choice;

    if (choice == 1) {
        sort(students.begin(), students.end(), [](Student a, Student b) {
            return a.roll < b.roll;
        });
    }
    else if (choice == 2) {
        sort(students.begin(), students.end(), [](Student a, Student b) {
            return a.name < b.name;
        });
    }
    else if (choice == 3) {
        sort(students.begin(), students.end(), [](Student a, Student b) {
            return a.marks > b.marks;
        });
    }
    else {
        cout << "Invalid Option!\n";
        return;
    }

    logAction("Sorted student records");
    cout << "Students Sorted!\n";
}

void showActions() {
    cout << "\n--- Recent Actions ---\n";
    for (auto &a : actions)
        cout << a << endl;
}

int main() {
    int choice;

    while (true) {
        cout << "\n=============================\n";
        cout << " STUDENT RECORD MANAGEMENT\n";
        cout << "=============================\n";
        cout << "1. Add Student\n";
        cout << "2. Display Students\n";
        cout << "3. Search Student\n";
        cout << "4. Update Student\n";
        cout << "5. Delete Student\n";
        cout << "6. Arrange/Sort Students\n";
        cout << "7. Recent Actions\n";
        cout << "8. Exit\n";
        cout << "Enter Choice: ";
        cin >> choice;

        switch(choice) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6: sortStudents(); break;
            case 7: showActions(); break;
            case 8: return 0;
            default: cout << "Invalid Choice!\n";
        }
    }
}
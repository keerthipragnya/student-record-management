
#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <limits>

using namespace std;

struct Student {
    int rollNo;
    string name;
    string branch;
    double cgpa;
};

vector<Student> students;

// Read integer safely
int readInt(string message) {
    int value;
    string line;

    while (true) {
        cout << message;
        getline(cin, line);

        stringstream ss(line);
        char extra;

        if (ss >> value && !(ss >> extra)) {
            return value;
        }

        cout << "Invalid input. Please enter an integer.\n";
    }
}

// Read decimal number safely
double readDouble(string message) {
    double value;
    string line;

    while (true) {
        cout << message;
        getline(cin, line);

        stringstream ss(line);
        char extra;

        if (ss >> value && !(ss >> extra)) {
            return value;
        }

        cout << "Invalid input. Please enter a number.\n";
    }
}

// Find student using roll number
int findStudent(int roll) {
    for (int i = 0; i < (int)students.size(); i++) {
        if (students[i].rollNo == roll) {
            return i;
        }
    }

    return -1;
}

// Save records to file
void saveData() {
    ofstream file("students.txt");

    if (!file) {
        cout << "Error saving data!\n";
        return;
    }

    for (const Student &s : students) {
        file << s.rollNo << " "
             << quoted(s.name) << " "
             << quoted(s.branch) << " "
             << s.cgpa << "\n";
    }

    file.close();
}

// Load records from file
void loadData() {
    ifstream file("students.txt");

    if (!file) {
        return;
    }

    Student s;

    while (file >> s.rollNo
                >> quoted(s.name)
                >> quoted(s.branch)
                >> s.cgpa) {
        students.push_back(s);
    }

    file.close();
}

// Add student
void addStudent() {
    Student s;

    cout << "\n--- ADD STUDENT ---\n";

    s.rollNo = readInt("Enter roll number: ");

    if (findStudent(s.rollNo) != -1) {
        cout << "Roll number already exists!\n";
        return;
    }

    cout << "Enter student name: ";
    getline(cin, s.name);

    cout << "Enter branch: ";
    getline(cin, s.branch);

    s.cgpa = readDouble("Enter CGPA: ");

    if (s.cgpa < 0 || s.cgpa > 10) {
        cout << "CGPA must be between 0 and 10.\n";
        return;
    }

    students.push_back(s);

    saveData();

    cout << "Student added successfully!\n";
}

// Display students
void displayStudents() {
    cout << "\n--- STUDENT RECORDS ---\n";

    if (students.empty()) {
        cout << "No student records found.\n";
        return;
    }

    cout << left
         << setw(12) << "Roll No"
         << setw(25) << "Name"
         << setw(20) << "Branch"
         << setw(10) << "CGPA" << "\n";

    cout << string(67, '-') << "\n";

    for (const Student &s : students) {
        cout << left
             << setw(12) << s.rollNo
             << setw(25) << s.name
             << setw(20) << s.branch
             << fixed << setprecision(2)
             << s.cgpa << "\n";
    }
}

// Search student
void searchStudent() {
    cout << "\n--- SEARCH STUDENT ---\n";

    int roll = readInt("Enter roll number to search: ");

    int index = findStudent(roll);

    if (index == -1) {
        cout << "Student not found!\n";
        return;
    }

    Student s = students[index];

    cout << "\nStudent found!\n";
    cout << "Roll Number: " << s.rollNo << "\n";
    cout << "Name: " << s.name << "\n";
    cout << "Branch: " << s.branch << "\n";
    cout << "CGPA: " << s.cgpa << "\n";
}

// Update student
void updateStudent() {
    cout << "\n--- UPDATE STUDENT ---\n";

    int roll = readInt("Enter roll number: ");

    int index = findStudent(roll);

    if (index == -1) {
        cout << "Student not found!\n";
        return;
    }

    cout << "Enter new name: ";
    getline(cin, students[index].name);

    cout << "Enter new branch: ";
    getline(cin, students[index].branch);

    double newCGPA = readDouble("Enter new CGPA: ");

    if (newCGPA < 0 || newCGPA > 10) {
        cout << "Invalid CGPA. Update cancelled.\n";
        return;
    }

    students[index].cgpa = newCGPA;

    saveData();

    cout << "Student updated successfully!\n";
}

// Delete student
void deleteStudent() {
    cout << "\n--- DELETE STUDENT ---\n";

    int roll = readInt("Enter roll number: ");

    int index = findStudent(roll);

    if (index == -1) {
        cout << "Student not found!\n";
        return;
    }

    students.erase(students.begin() + index);

    saveData();

    cout << "Student deleted successfully!\n";
}

// Sort students by roll number
void sortStudents() {
    if (students.empty()) {
        cout << "No records to sort!\n";
        return;
    }

    sort(students.begin(), students.end(),
         [](const Student &a, const Student &b) {
             return a.rollNo < b.rollNo;
         });

    saveData();

    cout << "Students sorted successfully!\n";

    displayStudents();
}

// Main function
int main() {

    loadData();

    int choice;

    do {
        cout << "\n";
        cout << "====================================\n";
        cout << "     STUDENT RECORD MANAGEMENT\n";
        cout << "====================================\n";

        cout << "1. Add Student\n";
        cout << "2. Display Students\n";
        cout << "3. Search Student\n";
        cout << "4. Update Student\n";
        cout << "5. Delete Student\n";
        cout << "6. Sort Students\n";
        cout << "7. Exit\n";

        cout << "====================================\n";

        choice = readInt("Enter your choice: ");

        switch (choice) {

            case 1:
                addStudent();
                break;

            case 2:
                displayStudents();
                break;

            case 3:
                searchStudent();
                break;

            case 4:
                updateStudent();
                break;

            case 5:
                deleteStudent();
                break;

            case 6:
                sortStudents();
                break;

            case 7:
                saveData();
                cout << "Thank you for using the system!\n";
                break;

            default:
                cout << "Invalid choice. Enter a number from 1 to 7.\n";
        }

    } while (choice != 7);

    return 0;
}

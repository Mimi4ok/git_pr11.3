// gitpr11.3.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <fstream>
#include <string>
using namespace std;

struct Student {
    string surname;
    string initials;
    int grades[5];
};

int readStudents(const string& filename, Student students[], int maxStudents) {
    ifstream file(filename);
    if (!file.is_open()) return 0;

    int count = 0;
    while (!file.eof() && count < maxStudents) {
        file >> students[count].surname >> students[count].initials;
        for (int i = 0; i < 5; ++i) file >> students[count].grades[i];
        count++;
    }
    file.close();
    return count;
}

void writeStudents(const string& filename, Student students[], int count) {
    ofstream file(filename);
    for (int i = 0; i < count; ++i) {
        file << students[i].surname << " " << students[i].initials;
        for (int j = 0; j < 5; ++j) file << " " << students[i].grades[j];
        file << endl;
    }
    file.close();
}

void addStudent(const string& filename, Student& s) {
    ofstream file(filename, ios::app);
    file << s.surname << " " << s.initials;
    for (int i = 0; i < 5; ++i) file << " " << s.grades[i];
    file << endl;
    file.close();
}

void printStudents(Student students[], int count) {
    for (int i = 0; i < count; ++i) {
        cout << students[i].surname << " " << students[i].initials << ": ";
        for (int j = 0; j < 5; ++j) cout << students[i].grades[j] << " ";
        cout << endl;
    }
}

int countTwos(Student& s) {
    int cnt = 0;
    for (int i = 0; i < 5; ++i) if (s.grades[i] == 2) cnt++;
    return cnt;
}

bool allFives(Student& s) {
    for (int i = 0; i < 5; ++i) if (s.grades[i] != 5) return false;
    return true;
}

bool hasThree(Student& s) {
    for (int i = 0; i < 5; ++i) if (s.grades[i] == 3) return true;
    return false;
}

bool hasOneTwo(Student& s) {
    return countTwos(s) >= 1;
}

bool hasMoreThanOneTwo(Student& s) {
    return countTwos(s) > 1;
}

int removeMoreThanOneTwo(Student students[], int count) {
    int newCount = 0;
    for (int i = 0; i < count; ++i) {
        if (!hasMoreThanOneTwo(students[i])) {
            students[newCount++] = students[i];
        }
    }
    return newCount;
}

int main() {
    const int MAX_STUDENTS = 1000;
    Student students[MAX_STUDENTS];
    string filename = "t.txt";
    int count = readStudents(filename, students, MAX_STUDENTS);
    int choice;

    do {
        cout << "\nMenu:\n";
        cout << "1. Show all students\n";
        cout << "2. Show students with all fives\n";
        cout << "3. Show students with threes\n";
        cout << "4. Show students with at least one two\n";
        cout << "5. Show students with more than one two\n";
        cout << "6. Remove students with more than one two\n";
        cout << "7. Add new student\n";
        cout << "0. Exit\n";
        cout << "Choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            printStudents(students, count);
            break;
        case 2:
            for (int i = 0; i < count; ++i) if (allFives(students[i])) cout << students[i].surname << " " << students[i].initials << endl;
            break;
        case 3:
            for (int i = 0; i < count; ++i) if (hasThree(students[i])) cout << students[i].surname << " " << students[i].initials << endl;
            break;
        case 4:
            for (int i = 0; i < count; ++i) if (hasOneTwo(students[i])) cout << students[i].surname << " " << students[i].initials << endl;
            break;
        case 5:
            for (int i = 0; i < count; ++i) if (hasMoreThanOneTwo(students[i])) cout << students[i].surname << " " << students[i].initials << endl;
            break;
        case 6:
            count = removeMoreThanOneTwo(students, count);
            writeStudents(filename, students, count);
            cout << "Students with more than one two removed from file.\n";
            break;
        case 7: {
            Student s;
            cout << "Enter surname: ";
            cin >> s.surname;
            cout << "Enter initials: ";
            cin >> s.initials;
            cout << "Enter 5 grades: ";
            for (int i = 0; i < 5; ++i) cin >> s.grades[i];
            addStudent(filename, s);
            if (count < MAX_STUDENTS) students[count++] = s;
            break;
        }
        case 0:
            cout << "Exiting program.\n";
            break;
        default:
            cout << "Invalid choice.\n";
        }
    } while (choice != 0);

    return 0;
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file

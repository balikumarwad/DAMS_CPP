#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include "../include/models.h"
#include "../include/teacher.h"

using namespace std;

void markAttendance(string currentSubject) {
    string date;
    cout << "\n--- MARK DAILY ATTENDANCE (" << currentSubject << ") ---\n";
    cout << "Enter Today's Date (YYYY-MM-DD): ";
    cin >> date;

    // NAYA LOGIC: Check if attendance is already marked for this date and subject
    ifstream checkFile("data/attendance.csv");
    string checkLine;
    bool alreadyMarked = false;

    if (checkFile.is_open()) {
        while (getline(checkFile, checkLine)) {
            stringstream ss(checkLine);
            string r, d, s, sub;
            getline(ss, r, ',');
            getline(ss, d, ',');
            getline(ss, s, ',');
            getline(ss, sub, ',');

            // Yadi date ra subject match vayo vane, hajiri vaisakyo!
            if (d == date && sub == currentSubject) {
                alreadyMarked = true;
                break;
            }
        }
        checkFile.close();
    }

    if (alreadyMarked) {
        cout << "\n[WARNING] Attendance for " << currentSubject << " on " << date << " has ALREADY been marked!\n";
        cout << "You cannot take attendance twice for the same subject on the same day.\n";
        return; // Program yahi bata farkanxa, naya data save hudaina
    }

    // Purano Attendance Save Garne Logic
    ifstream inFile("data/students.csv");
    ofstream outFile("data/attendance.csv", ios::app);

    if (!inFile.is_open()) {
        cout << "\n[ERROR] No students found!\n";
        return;
    }

    string line;
    cout << "\nEnter 'P' for Present or 'A' for Absent:\n";
    cout << "------------------------------------------\n";

    while (getline(inFile, line)) {
        stringstream ss(line);
        string rollNo, name, department;
        getline(ss, rollNo, ',');
        getline(ss, name, ',');
        getline(ss, department, ',');

        char status;
        cout << "Roll No: " << rollNo << " | Name: " << name << " -> (P/A): ";
        cin >> status;
        status = toupper(status);

        outFile << rollNo << "," << date << "," << status << "," << currentSubject << "\n";
    }

    inFile.close();
    outFile.close();
    cout << "\n[SUCCESS] " << currentSubject << " Attendance saved successfully!\n";
}
void viewTeacherReport(string currentSubject) {
    string searchDate;
    cout << "\n--- " << currentSubject << " ATTENDANCE REPORT ---\n";
    cout << "Enter Date (YYYY-MM-DD) or type 'ALL' for full record: ";
    cin >> searchDate;

    ifstream inFile("data/attendance.csv");
    if (!inFile.is_open()) {
        cout << "\n[ERROR] No attendance records found.\n";
        return;
    }

    string line;
    bool found = false;
    cout << "\n-------------------------------------------------\n";
    cout << "Roll No\t|\tDate\t\t|\tStatus\n";
    cout << "-------------------------------------------------\n";

    while (getline(inFile, line)) {
        stringstream ss(line);
        string rollNo, date, status, csvSubject;
        getline(ss, rollNo, ',');
        getline(ss, date, ',');
        getline(ss, status, ',');
        getline(ss, csvSubject, ','); // Naya column read garyo

        // Tyo date ko ra TYO TEACHER KO SUBJECT ko matra data dekhaune
        if ((searchDate == "ALL" || date == searchDate) && csvSubject == currentSubject) {
            cout << rollNo << "\t|\t" << date << "\t|\t" << status << "\n";
            found = true;
        }
    }
    inFile.close();
    cout << "-------------------------------------------------\n";

    if (!found) {
        cout << "No records found for " << currentSubject << " on this date.\n";
    }
}

void teacherMenu(string currentSubject) {
    int choice;
    bool backToMain = false;

    while (!backToMain) {
        cout << "\n==========================================\n";
        cout << "   TEACHER DASHBOARD - " << currentSubject << " \n";
        cout << "==========================================\n";
        cout << "1. Mark Daily Attendance\n";
        cout << "2. View Attendance Report\n";
        cout << "3. Back to Main Menu\n";
        cout << "==========================================\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: markAttendance(currentSubject); break;
            case 2: viewTeacherReport(currentSubject); break;
            case 3: backToMain = true; break;
            default: cout << "Invalid choice!\n";
        }
    }
}
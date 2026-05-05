#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <set> // NAYA: Unique dates track garna
#include "../include/models.h"
#include "../include/student.h"

using namespace std;

// ANSI Color Codes for Terminal
const string RESET = "\033[0m";
const string BOLD = "\033[1m";
const string RED = "\033[31m";
const string GREEN = "\033[32m";
const string CYAN = "\033[36m";
const string YELLOW = "\033[33m";

// 1. Aafno Attendance Herne Function
void viewAttendance() {
    string searchRoll;
    cout << CYAN << "\n--- STUDENT ATTENDANCE PORTAL ---\n" << RESET;
    cout << "Enter Your Roll Number: ";
    cin >> searchRoll;

    ifstream inFile("data/attendance.csv");
    if (!inFile.is_open()) {
        cout << RED << "\n[ERROR] Attendance records not found.\n" << RESET;
        return;
    }

    string line;
    int totalClasses = 0, presentClasses = 0, absentClasses = 0;
    bool found = false;
    
    // Set to store unique dates the student was present
    set<string> uniquePresentDates; 

    cout << CYAN << "\n----------------------------------------------------\n" << RESET;
    cout << BOLD << "Date\t\tStatus\t\tSubject\n" << RESET;
    cout << CYAN << "----------------------------------------------------\n" << RESET;

    while (getline(inFile, line)) {
        stringstream ss(line);
        string rollNo, date, status, subject;

        getline(ss, rollNo, ',');
        getline(ss, date, ',');
        getline(ss, status, ',');
        getline(ss, subject, ','); 

        if (rollNo == searchRoll) {
            found = true;
            totalClasses++;
            
            string coloredStatus;
            if (status == "P") {
                presentClasses++;
                uniquePresentDates.insert(date); // Add date to set (duplicates ignored automatically)
                coloredStatus = GREEN + "P" + RESET; // Green for Present
            } else if (status == "A") {
                absentClasses++;
                coloredStatus = RED + "A" + RESET; // Red for Absent
            }

            // Subject sahit print garne
            cout << date << "\t  " << coloredStatus << "\t\t" << subject << "\n";
        }
    }
    inFile.close();

    if (!found) {
        cout << YELLOW << "No attendance records found for Roll No: " << searchRoll << "\n" << RESET;
    } else {
        cout << CYAN << "----------------------------------------------------\n" << RESET;
        cout << "Total Classes    : " << totalClasses << "\n";
        cout << "Present Classes  : " << presentClasses << "\n";
        cout << "Absent Classes   : " << absentClasses << "\n";
        cout << BOLD << "Days Attended    : " << uniquePresentDates.size() << " Days\n" << RESET; // NAYA: Shows unique days
        
        float percentage = ((float)presentClasses / totalClasses) * 100;
        
        // Color code the percentage based on performance
        cout << "Attendance %     : ";
        if (percentage >= 80) cout << GREEN;
        else if (percentage >= 60) cout << YELLOW;
        else cout << RED;
        
        cout << BOLD << percentage << "%" << RESET << "\n";
        cout << CYAN << "----------------------------------------------------\n" << RESET;
    }
}

// 2. Student Dashboard
void studentMenu() {
    int choice;
    bool backToMain = false;

    while (!backToMain) {
        cout << CYAN << "\n==========================================\n" << RESET;
        cout << BOLD << "             STUDENT PORTAL               \n" << RESET;
        cout << CYAN << "==========================================\n" << RESET;
        cout << "1. View My Attendance Summary\n";
        cout << "2. Back to Main Menu\n";
        cout << CYAN << "==========================================\n" << RESET;
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                viewAttendance();
                break;
            case 2:
                backToMain = true;
                break;
            default:
                cout << RED << "Invalid choice! Please select 1 or 2.\n" << RESET;
        }
    }
}
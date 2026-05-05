#include <iostream>
#include <fstream>  // File handling ko lagi (read/write)
#include <string>
#include "../include/models.h"
#include "../include/admin.h"

using namespace std;

// 1. Naya Student Add Garne Function
void addStudent() {
    Student s;
    cout << "\n--- REGISTER NEW STUDENT ---\n";
    cout << "Enter Roll Number: ";
    cin >> s.rollNo;
    
    cin.ignore(); // cin pachi getline use garda buffer clear garna parcha
    
    cout << "Enter Full Name: ";
    getline(cin, s.name); // getline le space vako naam pani lincha (eg: Bali Kumar)
    
    cout << "Enter Department/Class: ";
    getline(cin, s.department);

    // File lai Append Mode (ios::app) ma kholne taki purano data delete nahos
    ofstream outFile("data/students.csv", ios::app);
    
    if (outFile.is_open()) {
        // CSV format ma comma (,) diyera data write garne
        outFile << s.rollNo << "," << s.name << "," << s.department << "\n";
        outFile.close(); // Save and close
        cout << "\n[SUCCESS] Student saved successfully in students.csv!\n";
    } else {
        cout << "\n[ERROR] Could not open data/students.csv file. Make sure 'data' folder exists.\n";
    }
}

// 2. Naya Teacher Add Garne Function
void addTeacher() {
    Teacher t;
    cout << "\n--- REGISTER NEW TEACHER ---\n";
    cout << "Enter Teacher ID (e.g., T-01): ";
    cin >> t.teacherID;
    
    cin.ignore();
    
    cout << "Enter Full Name: ";
    getline(cin, t.name);
    
    cout << "Enter Subject: ";
    getline(cin, t.subject);
    
    cout << "Enter Login Password: ";
    cin >> t.password; // Password ma space hudaina vanera cin nai use gareko

    ofstream outFile("data/teachers.csv", ios::app);
    
    if (outFile.is_open()) {
        outFile << t.teacherID << "," << t.name << "," << t.subject << "," << t.password << "\n";
        outFile.close();
        cout << "\n[SUCCESS] Teacher profile created securely in teachers.csv!\n";
    } else {
        cout << "\n[ERROR] Could not open data/teachers.csv file.\n";
    }
}

// 3. Admin ko Dashboard/Menu
void adminMenu() {
    int choice;
    bool backToMain = false;

    while (!backToMain) {
        cout << "\n==========================================\n";
        cout << "         SYSTEM ADMIN DASHBOARD           \n";
        cout << "==========================================\n";
        cout << "1. Register New Student\n";
        cout << "2. Register New Teacher\n";
        cout << "3. Back to Main Menu\n";
        cout << "==========================================\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                addStudent();
                break;
            case 2:
                addTeacher();
                break;
            case 3:
                backToMain = true;
                break;
            default:
                cout << "Invalid choice! Please select 1, 2, or 3.\n";
        }
    }
}
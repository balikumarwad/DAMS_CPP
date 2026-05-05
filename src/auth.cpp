#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include "../include/models.h"
#include "../include/auth.h"

using namespace std;

// Helper lambda function to trim whitespace and newlines from strings securely
auto trim_str = [](string s) {
    size_t start = s.find_first_not_of(" \n\r\t");
    if (start == string::npos) return string(""); 
    size_t end = s.find_last_not_of(" \n\r\t");
    return s.substr(start, end - start + 1);
};

// 1. Admin Login (Hardcoded PIN)
bool adminLogin() {
    string pin;
    cout << "\n--- ADMIN AUTHENTICATION ---\n";
    cout << "Enter Admin PIN: ";
    cin >> pin;

    // Default system PIN
    if (pin == "12345") {
        cout << "\n[SUCCESS] Access Granted! Welcome Administrator.\n";
        return true;
    } else {
        cout << "\n[ERROR] Invalid PIN! Access Denied.\n";
        return false;
    }
}

// 2. Teacher Login (Check from teachers.csv)
bool teacherLogin(string &currentSubject) {
    string inputID, inputPass;
    cout << "\n--- TEACHER AUTHENTICATION ---\n";
    cout << "Enter Teacher ID: ";
    cin >> inputID;
    cout << "Enter Password: ";
    cin >> inputPass;

    ifstream inFile("data/teachers.csv");
    if (!inFile.is_open()) {
        cout << "\n[ERROR] No teachers registered yet.\n";
        return false;
    }

    // Clean user inputs before the loop starts
    string cleanInputID = trim_str(inputID);
    string cleanInputPass = trim_str(inputPass);

    string line;
    while (getline(inFile, line)) {
        if(line.empty()) continue; // Skip empty rows
        
        stringstream ss(line);
        string id, name, subject, password;

        getline(ss, id, ',');
        getline(ss, name, ',');
        getline(ss, subject, ',');
        getline(ss, password, ',');

        // Trim file data and compare securely
        if (trim_str(id) == cleanInputID && trim_str(password) == cleanInputPass) {
            cout << "\n[SUCCESS] Welcome, Teacher " << trim_str(name) << "!\n";
            currentSubject = trim_str(subject); 
            inFile.close();
            return true;
        }
    }
    
    inFile.close();
    cout << "\n[ERROR] Invalid Teacher ID or Password!\n";
    return false;
}

// 3. Student Login (Check from students.csv)
bool studentLogin() {
    string inputRoll;
    cout << "\n--- STUDENT AUTHENTICATION ---\n";
    cout << "Enter Roll Number: ";
    cin >> inputRoll;

    ifstream inFile("data/students.csv");
    if (!inFile.is_open()) {
        cout << "\n[ERROR] No students registered yet.\n";
        return false;
    }

    // Clean user input
    string cleanInputRoll = trim_str(inputRoll);

    string line;
    while (getline(inFile, line)) {
        if(line.empty()) continue; // Skip empty rows

        stringstream ss(line);
        string rollNo, name, department;

        getline(ss, rollNo, ',');
        getline(ss, name, ',');
        getline(ss, department, ',');

        // Trim file data and compare securely
        if (trim_str(rollNo) == cleanInputRoll) {
            cout << "\n[SUCCESS] Welcome, Student " << trim_str(name) << "!\n";
            inFile.close();
            return true;
        }
    }

    inFile.close();
    cout << "\n[ERROR] Invalid Roll Number! Student not found.\n";
    return false;
}
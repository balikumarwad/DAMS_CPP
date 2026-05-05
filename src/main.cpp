#include <iostream>
#include <string>
#include "../include/models.h" 
#include "../include/admin.h"  
#include "../include/teacher.h" 
#include "../include/student.h" 
#include "../include/auth.h" 

using namespace std;

// ANSI Color Codes for Main Menu
const string RESET = "\033[0m";
const string BOLD = "\033[1m";
const string CYAN = "\033[36m";
const string YELLOW = "\033[33m";

int main() {
    int choice;
    bool isRunning = true;

    while (isRunning) {
        // Clear screen (Windows ko lagi "cls", Linux/Mac ko lagi "clear")
        system("cls"); 

        // Centered ASCII Art using Raw String Literal
        cout << CYAN << BOLD << R"(
               ____      _      __  __    ____  
              |  _ \    / \    |  \/  |  / ___| 
              | | | |  / _ \   | |\/| |  \___ \ 
              | |_| | / ___ \  | |  | |   ___) |
              |____/ /_/   \_\ |_|  |_|  |____/ 
        )" << RESET << "\n";
        
        cout << YELLOW << "      ============================================\n" << RESET;
        cout << BOLD   << "          DIGITAL ATTENDANCE MANAGEMENT SYSTEM    \n" << RESET;
        cout << YELLOW << "      ============================================\n\n" << RESET;
        
        cout << "                1. System Administrator           \n";
        cout << "                2. Teacher Portal                 \n";
        cout << "                3. Student Portal                 \n";
        cout << "                4. Exit System                    \n";
        
        cout << YELLOW << "\n      ============================================\n" << RESET;
        cout << "        Enter your choice (1-4): ";
        cin >> choice;

        switch (choice) {
            case 1:
                if (adminLogin()) adminMenu();
                break;
            case 2:
            {
                string loggedInSubject; 
                if (teacherLogin(loggedInSubject)) teacherMenu(loggedInSubject); 
                break;
            }
            case 3:
                if (studentLogin()) studentMenu(); 
                break;
            case 4:
                cout << CYAN << "\nExiting System... Thank you for using DAMS!\n\n" << RESET;
                isRunning = false;
                break;
            default:
                cout << "\nInvalid choice! Press enter to try again.\n";
                cin.ignore();
                cin.get();
        }
    }
    return 0;
}
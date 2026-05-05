#ifndef MODELS_H
#define MODELS_H

#include <string>

// Student ko data hold garne structure
struct Student {
    std::string rollNo;
    std::string name;
    std::string department;
};

// Teacher ko data hold garne structure
struct Teacher {
    std::string teacherID;
    std::string name;
    std::string subject;
    std::string password; // Login garna ko lagi
};

// Attendance ko data hold garne structure
struct Attendance {
    std::string rollNo;
    std::string date;      // Format: YYYY-MM-DD
    std::string status;    // 'P' for Present, 'A' for Absent
};

#endif
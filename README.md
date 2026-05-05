# 🎓 Digital Attendance Management System (DAMS)

A robust, offline-first console application developed in C++ using a modular 3-tier architecture. DAMS is designed to eliminate manual, paper-based attendance tracking by utilizing efficient C++ file-handling mechanisms (`.csv`), making it highly suitable for academic environments requiring low-resource, database-free solutions.

## ✨ Key Features

* **🔐 3-Tier Role-Based Security:** Isolated access levels for System Administrators, Teachers, and Students to ensure data integrity.
* **📁 Database-Free Storage:** Relies entirely on local `.csv` file handling for persistent data storage, operating completely offline.
* **🛡️ Smart Validation:** Includes algorithms to prevent duplicate attendance marking for the same subject on the same day.
* **📊 Real-Time Analytics:** Automatically calculates and displays total classes, unique days attended, and precise attendance percentages with color-coded feedback.
* **🎨 Interactive UI:** Features a clean, centered terminal interface powered by custom ASCII art and ANSI color codes for a modern command-line experience.

---

## 🏗️ System Architecture

The system is strictly divided into three distinct modules:

1. **System Administrator:** Access secured by a master PIN. Responsible for registering new Student records and creating Teacher profiles (assigning IDs, subjects, and passwords).
2. **Teacher Portal:** Secured via ID/Password validation. Teachers can view their assigned class list, iteratively mark daily attendance (Present/Absent), and generate subject-specific attendance reports.
3. **Student Portal:** A read-only dashboard where students log in using their Roll Number to view their comprehensive attendance summary and performance percentage.

---

## 🗂️ Project Structure

The project strictly follows a modular C++ structure[cite: 3]:
```text
DAMS_CPP/
│
├── data/                  # Contains all persistent CSV database files[cite: 3]
│   ├── attendance.csv     # Stores daily attendance logs[cite: 3]
│   ├── students.csv       # Stores registered student records[cite: 3]
│   └── teachers.csv       # Stores registered teacher profiles[cite: 3]
│
├── include/               # Header files (.h) containing function declarations[cite: 3]
│   ├── admin.h            # Administrator logic declarations[cite: 3]
│   ├── auth.h             # Authentication logic declarations[cite: 3]
│   ├── models.h           # Core data structures (Student, Teacher, Attendance structs)[cite: 3]
│   ├── student.h          # Student module declarations[cite: 3]
│   ├── teacher.h          # Teacher module declarations[cite: 3]
│   └── utils.h            # String manipulation and helper functions[cite: 3]
│
└── src/                   # Source files (.cpp) containing the main business logic[cite: 3]
    ├── admin.cpp          # Administrator implementations[cite: 3]
    ├── auth.cpp           # Secure login verifications[cite: 3]
    ├── main.cpp           # Program entry point and main menu loop[cite: 3]
    ├── student.cpp        # Student dashboard and percentage calculations[cite: 3]
    ├── teacher.cpp        # Attendance marking and reporting logic[cite: 3]
    └── utils.cpp          # Implementation of trim functions and utilities[cite: 3]

## 🚀 How to Build and Run

### Prerequisites

- A C++ compiler (e.g., GCC/MinGW)
- A terminal or command prompt

### Compilation

Navigate to the root directory of the project and compile all source files:

```bash
g++ src/main.cpp src/admin.cpp src/auth.cpp src/student.cpp src/teacher.cpp src/utils.cpp -o dams
```

### Execution

**Windows:**
```bash
dams.exe
```

**Linux / macOS:**
```bash
./dams
```

---

## 🧪 Testing Credentials

When running the system for the first time, use the default administrator credentials:

| Role  | Credential | Value   |
|-------|------------|---------|
| Admin | PIN        | `12345` |

> **Note:** Once logged in as Admin, you can register new Teachers and Students to test the other respective portals.

---

## 👥 Contributors

Developed as a Computer Engineering academic project at **Himalayan Whitehouse International College**.

| Name              |
|-------------------|
| Bali Kumar Wad    |
| Rejan Dhungana    |
| Aaditya Deep      |
| Aaryan Keshari    |

<p align="center">Built with ❤️ using C++</p>

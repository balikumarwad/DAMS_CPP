#ifndef AUTH_H
#define AUTH_H

#include <string>

bool adminLogin();
bool teacherLogin(std::string &currentSubject);
bool studentLogin();

#endif
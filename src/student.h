#ifndef CAMPUS_COMPASS_STUDENT_H
#define CAMPUS_COMPASS_STUDENT_H
#include <string>
#include <vector>

struct Student
{
  std::string name;
  std::string studentID;
  int locationID;
  std::vector<std::string> classCodes;

};

#endif // CAMPUS_COMPASS_STUDENT_H

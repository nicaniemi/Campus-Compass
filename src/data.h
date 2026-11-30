#ifndef CAMPUS_COMPASS_CLASSDATA_H
#define CAMPUS_COMPASS_CLASSDATA_H

#include <string>

struct Edge // Define what an edge is
{
  int LocationID_1;
  int LocationID_2;
  std::string Name_1;
  std::string Name_2;
  int time;
};

struct Class
{
  std::string classCode;
  int locationID;
  std::string startTime;
  std::string endTime;
};


#endif // CAMPUS_COMPASS_CLASSDATA_H

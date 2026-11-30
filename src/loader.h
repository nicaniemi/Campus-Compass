#ifndef CAMPUS_COMPASS_LOADER_H
#define CAMPUS_COMPASS_LOADER_H

#include <vector>
#include <string>
#include "data.h"

std::vector<Edge> loadEdges(const std::string& filename);
std::vector<Class> loadClasses(const std::string& filename);
#endif // CAMPUS_COMPASS_LOADER_H

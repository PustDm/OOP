#pragma once
#include <algorithm>
#include <istream>
#include <sstream>
#include <string>

inline bool parseCoords(std::istream& in, int& x, int& y) {
    std::string coords;
    if (!std::getline(in >> std::ws, coords) || coords.empty()) return false;
    std::replace(coords.begin(), coords.end(), ',', ' ');
    std::istringstream cs(coords);
    return static_cast<bool>(cs >> x >> y);
}

#pragma once

#include <map>
#include <string>
#include <vector>

struct Room {
    std::vector<std::string> map, maze;
};

using RoomMap = std::map<char, Room>;

RoomMap loadInput(const std::string& path);
long long solveRooms(const RoomMap& rooms, int levels = 9);
long long solveFile(const std::string& path, int levels = 9);

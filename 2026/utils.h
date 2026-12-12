#pragma once
#include <vector>
#include <string>
#include <iostream>
#include <fstream>
#include <array>
#include <algorithm>
#include <cctype>
#include <utility>

using namespace std;

constexpr float PI = 3.14159265f;

inline std::vector<string> ReadFile(string path)
{
    std::vector<string> result;
    std::ifstream file(path.c_str());

    if (file.is_open())
    {
        string line;
        while (std::getline(file, line))
        {
            result.push_back(line);
        }
    }
    return result;
}

inline vector<string> split(string s, const string& delimiter)
{
    vector<string> toReturn;

    size_t pos = 0;
    std::string token;
    while ((pos = s.find(delimiter)) != std::string::npos) {
        token = s.substr(0, pos);
        toReturn.push_back(token);
        s.erase(0, pos + delimiter.length());
    }
    toReturn.push_back(s);

    return toReturn;
}

// trim from start (in place)
static inline void ltrim(std::string& s) {
    s.erase(s.begin(), std::find_if(s.begin(), s.end(), [](unsigned char ch) {
        return !std::isspace(ch);
        }));
}

// trim from end (in place)
static inline void rtrim(std::string& s) {
    s.erase(std::find_if(s.rbegin(), s.rend(), [](unsigned char ch) {
        return !std::isspace(ch);
        }).base(), s.end());
}

// trim from both ends (in place)
static inline void trim(std::string& s) {
    rtrim(s);
    ltrim(s);
}

// trim from start (copying)
static inline std::string ltrim_copy(std::string s) {
    ltrim(s);
    return s;
}

// trim from end (copying)
static inline std::string rtrim_copy(std::string s) {
    rtrim(s);
    return s;
}

// trim from both ends (copying)
static inline std::string trim_copy(std::string s) {
    trim(s);
    return s;
}

inline bool insideField(int row, int col, int width, int height)
{
    if (row < 0) { return false; }
    if (col < 0) { return false; }
    if (col >= width) { return false; }
    if (row >= height) { return false; }

    return true;
}

inline bool insideField(std::pair<int, int> position, int width, int height)
{
    return insideField(position.first, position.second, width, height);
}

enum class Directions {
    NORTH, SOUTH, EAST, WEST, NORTHEAST, NORTHWEST, SOUTHEAST, SOUTHWEST, NONE
};

inline std::pair<int, int> getNextPosition(int row, int col, Directions dir)
{
    switch (dir)
    {
    case Directions::NORTH:
        return { row - 1, col + 0 };
    case Directions::SOUTH:
        return { row + 1, col + 0 };
    case Directions::EAST:
        return { row + 0, col + 1 };
    case Directions::WEST:
        return { row + 0, col - 1 };
    case Directions::NORTHEAST:
        return { row - 1, col + 1 };
    case Directions::NORTHWEST:
        return { row - 1, col - 1 };
    case Directions::SOUTHEAST:
        return { row + 1, col + 1 };
    case Directions::SOUTHWEST:
        return { row + 1, col - 1 };
    }
    return { row, col };
}

inline std::pair<int, int> getNextPosition(std::pair<int, int> pos, Directions dir)
{
    return getNextPosition(pos.first, pos.second, dir);
}

inline Directions turn90Degress(Directions dir)
{
    switch (dir)
    {
    case Directions::NORTH:
        return Directions::EAST;
    case Directions::SOUTH:
        return Directions::WEST;
    case Directions::EAST:
        return Directions::SOUTH;
    case Directions::WEST:
        return Directions::NORTH;
    case Directions::NORTHEAST:
        return Directions::SOUTHEAST;
    case Directions::NORTHWEST:
        return Directions::NORTHEAST;
    case Directions::SOUTHEAST:
        return Directions::SOUTHWEST;
    case Directions::SOUTHWEST:
        return Directions::NORTHWEST;
    }
    return dir;
}

inline Directions turnMinus90Degress(Directions dir)
{
    switch (dir)
    {
    case Directions::NORTH:
        return Directions::WEST;
    case Directions::SOUTH:
        return Directions::EAST;
    case Directions::EAST:
        return Directions::NORTH;
    case Directions::WEST:
        return Directions::SOUTH;
    case Directions::NORTHEAST:
        return Directions::NORTHWEST;
    case Directions::NORTHWEST:
        return Directions::SOUTHWEST;
    case Directions::SOUTHEAST:
        return Directions::NORTHEAST;
    case Directions::SOUTHWEST:
        return Directions::SOUTHEAST;
    }
    return dir;
}

// Las plantillas no necesitan inline
template<typename T>
T GetValueFromBoard(const std::vector<std::vector<T>>& board, int row, int col)
{
    return board[row][col];
}

template<typename T>
T GetValueFromBoard(const std::vector<std::vector<T>>& board, pair<int, int> position)
{
    return GetValueFromBoard(board, position.first, position.second);
}

// Esta es una función normal (no plantilla), por eso sí necesita inline
inline char GetValueFromBoard(const std::vector<std::string>& board, pair<int, int> position)
{
    return board[position.first][position.second];
}

// Las funciones constexpr ya son inline implícitamente
constexpr auto all8Directions() {
    return std::array<Directions, 8>{
        Directions::EAST, Directions::WEST,
            Directions::NORTH, Directions::SOUTH,
            Directions::NORTHEAST, Directions::NORTHWEST,
            Directions::SOUTHEAST, Directions::SOUTHWEST
    };
}

constexpr auto all4Directions() {
    return std::array<Directions, 4>{
        Directions::EAST, Directions::WEST,
            Directions::NORTH, Directions::SOUTH,
    };
}
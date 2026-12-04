// 2025.cpp : Este archivo contiene la función "main". La ejecución del programa comienza y termina ahí.
//

#include "utils.h"
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <regex>
#include <functional>
#include <set>
#include <numeric>
#include <limits.h>
#include <array>
#include <queue>
#include <iomanip>
#include <stack>
#include <bitset>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <cmath>
#include <iterator>
#include <future>
using namespace std;

void day1()
{
    auto fileTxt = ReadFile("./input/day1.txt");
    
    std::map<int, int> counters;
    for (auto l : fileTxt)
    {
        int value = atoi(l.c_str());

        if (!counters.contains(value))
        {
            counters[value] = 0;
        }
        counters[value]++;
    }

    std::vector<std::pair<int, int>> sortedCounters;
    for (auto kvp : counters)
    {
        sortedCounters.push_back({ kvp.first, kvp.second });
    }

    std::sort(sortedCounters.begin(), sortedCounters.end(), [](const std::pair<int, int>& a, const std::pair<int, int>& b) 
        {
            if (a.second < b.second) { return false; }
            if (a.second > b.second) { return true; }
            return a.first < b.first;
        });

    long long resultA = sortedCounters[0].first * sortedCounters[1].first * sortedCounters[2].first;

    std::cout << "Day 1 => " << resultA << "\n";

    long long resultB = sortedCounters[sortedCounters.size()-1].first 
                    * sortedCounters[sortedCounters.size() - 2].first 
                    * sortedCounters[sortedCounters.size() - 3].first;

     std::cout << "Day 1_B=> " << resultB << "\n";
}

long long day2Solver(const std::string& input)
{

    char currentLetter = 'r';
    std::map<char, int> positions = {
        { 'r', 0 },{ 'o',1 },{ 'y',2 },{ 'g',3 },{ 'b',4 },{ 'v',5 }
    };

    long long count = 0;

    for (char c :input)
    {
        int origin = positions[currentLetter];
        int destiny = positions[c];

        if (origin == destiny)
        {
            count += 6;
        }
        else
        {
            int toAdd = (destiny - origin + 6) % 6;
            count += toAdd;
        }

        currentLetter = c;
    }
    return count;
}

long long day2B(const std::string& input)
{
    std::string newInput = input;

    std::map<char, int> newScores = {
        { 'r', 6 },{ 'o',1 },{ 'y',2 },{ 'g',3 },{ 'b',4 },{ 'v',5 }
    };

    std::sort(newInput.begin(), newInput.end(), [&newScores](const char a, const char b) {
        
        int scoreA = newScores[a];
        int scoreB = newScores[b];
        
        return scoreA > scoreB;
    });

    return day2Solver(newInput);
}

void day2()
{
    auto fileTxt = ReadFile("./input/day2.txt");
    auto solA = day2Solver(fileTxt[0]);
    auto solB = day2B(fileTxt[0]);

    std::cout << "Day 2 => " << solA << "\n";
    std::cout << "Day 2_B => " << solB << "\n";
}

long long day3A(const std::vector<std::string>& board)
{
    int width = board[0].size();
    int height = board.size();

    long long countA = 0;

    for (int row = 0; row < height; ++row)
    {
        for (int idx0 = 0; idx0 < width; ++idx0)
        {
            if (board[row][idx0] == '.') { continue; }
            for (int idx1 = idx0 + 1; idx1 < width; ++idx1)
            {
                if (board[row][idx1] == '.') { continue; }

                int size = idx1 - idx0;
                if (row + size >= height) { continue; }

                if (board[row + size][idx0] == '#' && board[row + size][idx1] == '#')
                {
                    ++countA;
                }
            }
        }
    }

    std::cout << "day3 => " << countA << "\n";
    return countA;
}

long long day3GetSquares(const std::vector<std::string>& board, int width, int height, int r0, int c0)
{
    long long result = 0;

    //if we have this type of square
    //..P0
    //......P1
    //P2
    //....P3

    //we try to get the line from P0 to P1, so we only need to go from p0 to the right and down
    //but, we need to ignore the squares wuere p0 and p1 are in the same line, because we are counting multiple times
    //and they are the partA

    for (int row = r0 + 1; row < height; ++row)
    {
        for (int col = c0+1; col < width; ++col)
        {
            if (board[row][col] == '.') { continue; }
            if (col == c0) { continue; }

            int diffRows = row - r0;
            int diffCol = col - c0;

            int rowP2 = r0 - diffCol;
            int colP2 = c0 + diffRows;

            if (rowP2 < 0 || rowP2 >= height) { continue; }
            if (colP2 < 0 || colP2 >= width) { continue; }

            if (board[rowP2][colP2] == '.') { continue; }

            int rowP3 = rowP2 + diffRows;
            int colP3 = colP2 + diffCol;

            if (rowP3 < 0 || rowP3 >= height) { continue; }
            if (colP3 < 0 || colP3 >= width) { continue; }

            if (board[rowP3][colP3] == '.') { continue; }

            ++result;
        }
    }
    return result;
}

void day3B(const std::vector<std::string>& board, long long partA)
{
    int width = board[0].size();
    int height = board.size();

    long long count = partA;

    for (int row = 0; row < height; ++row)
    {
        for (int col = 0; col < width; ++col)
        {
            if (board[row][col] == '.') { continue; }
            count += day3GetSquares(board, width, height, row, col);
        }
    }

    std::cout << "day3_B => " << count << "\n";
}

void day3()
{
    auto board = ReadFile("./input/day3.txt");
    auto partA = day3A(board);
    day3B(board, partA);
}

bool day4PartACheckask(const std::string& str, int maskSize)
{
    std::string subStr = str.substr(0, maskSize);
    std::string newStr = str;

    for (int i = maskSize; i < str.size(); ++i)
    {
        int indexSubStr = i % subStr.size();
        char c0 = subStr[indexSubStr];
        char c1 = newStr[i];

        if (c0 == c1) { continue; }

        if (c0 == '?' && c1 != '?')
        {
            subStr[indexSubStr] = newStr[i];
            continue;
        }
        if (c1 == '?' && c0 != '?')
        {
            newStr[i] = subStr[indexSubStr];
            continue;
        }

        return false;
    }

    /*
    for (int i = 0; i < str.size(); ++i)
    {
        int endPtr = i + maskSize;

        if (endPtr >= str.size()) { continue; }//maybe return true;

        char c0 = str[i];
        char c1 = str[endPtr];

        if (c0 == c1 || c0 == '?' || c1 == '?') { continue; }
        return false;
    }
    */

    return true;
}

int day4PartA(const std::string& str)
{
    for (int i = 1; i <= str.size(); ++i)
    {
        if (day4PartACheckask(str, i))
        {
            return i;
        }
    }
    return str.size();
}

void day4()
{
    auto fileTxt = ReadFile("./input/day4.txt");
    int countA = 0;
    std::string txtPartB = "";
    for (auto line : fileTxt)
    {
        countA += day4PartA(line);
        txtPartB += line;
    }
    std::cout << "day4 => " << countA << "\n";
    std::cout << "day4_b => " << day4PartA(txtPartB) << "\n";
}

int main()
{
    day1();
    day2();
    day3();
    day4();
   /* day2();
    day3();
    day4();
    day5();
    day6();
    day7();
    day8();
    day9();
    day10();
    day11();
    day12();*/
}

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

int main()
{
    day1();
    day2();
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

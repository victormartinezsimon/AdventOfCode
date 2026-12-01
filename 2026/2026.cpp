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

int day1_partA(int start, int size, std::vector<std::string>& movements)
{
    int value = start;
    int result = 0;

    for (auto&& movement : movements)
    {
        int multiplier = 1;
        if (movement[0] == 'L')
        {
            multiplier = -1;
        }

        int number = atoi(movement.substr(1).c_str());
        number *= multiplier;

        value = (value + number + size) % size;
        if (value == 0)
        {
            ++result;
        }
    }
    return result;
}

int day1_partB(int start, int size, std::vector<std::string>& movements)
{
    int value = start;
    int result = 0;

    for (auto&& movement : movements)
    {
        int multiplier = 1;
        if (movement[0] == 'L')
        {
            multiplier = -1;
        }
        int number = atoi(movement.substr(1).c_str());

        int totalLaps = number / size;
        number = number - (totalLaps * size);

        result += totalLaps;

        number *= multiplier;

        int oldValue = value;
        value += number;

        if ((value < 0 || value > size) && oldValue != 0)
        {
            result++;
        }

        value = ( value + size ) % size;
    }
    return result;
}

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

int main()
{
    day1();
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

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

enum class day5_operations {OCT, TRANSFORM, APPEND, MULT, DIV, BACK, NONE};

struct day5_operation
{
    day5_operations op;
    std::function<long long(long long)>func;
    std::string func_str;
};

long long day5_transformBase(long long value, int base)
{
    std::vector<int> result;
    while (value != 0)
    {
        int left = value % base;
        value = value / base;
        result.push_back(left);
    }

    //173 => 5,5,2

    std::string toReturStr = "";
    for (auto v: result)
    {
        toReturStr = std::to_string(v) + toReturStr;
    }

    return atoll(toReturStr.c_str());
}

std::vector<day5_operation> day5_GetOperations(const std::string& file)
{
    auto fileTxt = ReadFile(file);

    auto instructions = split(fileTxt[0], " ");

    std::vector<day5_operation> myOperations;
    {
        day5_operation opNone;
        opNone.op = day5_operations::NONE;
        opNone.func = [](long long value) {
            return value;
            };
        opNone.func_str = "[NONE]";
        myOperations.push_back(opNone);
    }

    for (auto ins : instructions)
    {
        if (ins[1] == 'o')
        {
            day5_operation op;
            op.op = day5_operations::OCT;
            op.func = [](long long value) {
                return day5_transformBase(value, 8);
                };
            op.func_str = ins;
            myOperations.push_back(op);
        }
        else
        {
            if (ins[1] == '/')
            {
                int divisor = ins[2] - '0';
                day5_operation op;
                op.op = day5_operations::DIV;
                op.func = [divisor](long long value) {
                    return value / divisor;
                    };
                op.func_str = ins;
                myOperations.push_back(op);
            }
            else
            {
                if (ins[1] == '*')
                {
                    int mult = ins[2] - '0';
                    day5_operation op;
                    op.op = day5_operations::MULT;
                    op.func = [mult](long long value) {
                        return value * mult;
                        };
                    op.func_str = ins;
                    myOperations.push_back(op);
                }
                else
                {
                    if (ins[1] == 'b')
                    {
                        day5_operation op;
                        op.op = day5_operations::BACK;
                        op.func = [](long long value) {
                            return value / 10;
                            };
                        op.func_str = ins;
                        myOperations.push_back(op);
                    }
                    else
                    {
                        if (ins.size() == 3)
                        {
                            int val = ins[1] - '0';
                            day5_operation op;
                            op.op = day5_operations::APPEND;
                            op.func = [val](long long value) {
                                return value * 10 + val;
                                };
                            op.func_str = ins;
                            myOperations.push_back(op);
                        }
                        else
                        {
                            int val1 = ins[1] - '0';
                            int val2 = ins[4] - '0';

                            day5_operation op;
                            op.op = day5_operations::TRANSFORM;
                            op.func = [val1, val2](long long value) {
                                
                                int totalDigits = value== 0? 1:log10(value) +1;
                                std::vector<int> digits(totalDigits,0 );

                                int index = 0;
                                while (value != 0)
                                {
                                    int d = value % 10;
                                    value = value / 10;
                                    digits[index] = d;
                                    ++index;
                                }

                                std::string newValue = "";
                                for (int i = 0; i < totalDigits; ++i)
                                {
                                    auto d = digits[i];
                                    if (d == val1)
                                    {
                                        d = val2;
                                    }

                                    newValue = std::to_string(d) + newValue;
                                }

                                return atoll(newValue.c_str());
                            };
                            op.func_str = ins;
                            myOperations.push_back(op);
                        }
                    }
                }
            }
        }
    }
    return myOperations;
}

std::string day5_GetKey(const std::vector<int> operationsLeft, long long currentValue)
{
    std::string result = std::to_string(currentValue) + "_";

    for (auto op : operationsLeft)
    {
        result += std::to_string(op);
    }

    return result;
}


long long day5_Calculate(const std::vector<day5_operation>& op, long long currentValue, std::vector<int> operationsLeft, std::map<std::string, long long>& cache)
{
    if (operationsLeft.size() == 0)
    {
        return currentValue;
    }

    auto key = day5_GetKey(operationsLeft, currentValue);

    if (cache.contains(key))
    {
        return cache[key];
    }

    int operationID = operationsLeft[0];
    operationsLeft.erase(operationsLeft.begin());

    auto newValue = op[operationID].func(currentValue);

    auto result = day5_Calculate(op, newValue, operationsLeft, cache);

    cache[key] = result;
    return result;
}

long long day5_CalculateB(const std::vector<day5_operation>& op, long long currentValue, std::vector<int> operationsLeft, std::map<std::string, long long>& cache)
{
    if (operationsLeft.size() == 0)
    {
        return currentValue;
    }

    auto key = day5_GetKey(operationsLeft, currentValue);

    if (cache.contains(key))
    {
        return cache[key];
    }

    int operationID = operationsLeft[0];
    operationsLeft.erase(operationsLeft.begin());

    auto newValue = op[operationID].func(currentValue);

    if (newValue != 0 && log10(newValue) + 1 >= 5)
    {
        //force stop
        cache[key] = currentValue;
        return currentValue;
    }

    auto result = day5_CalculateB(op, newValue, operationsLeft, cache);

    cache[key] = result;
    return result;
}

long long day5_PartA(const std::vector<day5_operation>& op, int totalPermutations)
{
    long long totalCalculations = pow(op.size(), totalPermutations);

    std::map<std::string, long long> cache;

    std::set<long long> allValues;

    for (long long i = 0; i < totalCalculations; ++i)
    {
        std::vector<int> operationsToDo(totalPermutations, 0);
        long long operInt = day5_transformBase(i, op.size());
        int index = 0;
        while (operInt != 0)
        {
            long long v = operInt % 10;
            operInt = operInt / 10;
            operationsToDo[index] = v;
            ++index;
        }

        std::reverse(operationsToDo.begin(), operationsToDo.end());

        auto res = day5_Calculate(op, 0, operationsToDo, cache);
        allValues.insert(res);
    }

    long long result = 0;
    for (auto v : allValues)
    {
        result += v;
    }
    return result;
}

long long day5_partB(const std::vector<day5_operation>& operations)
{
    std::vector<int> numbersToAnalize;
    std::set<int> numbersKnown;

    numbersToAnalize.push_back(0);

    while (!numbersToAnalize.empty())
    {
        auto number = numbersToAnalize[0];
        numbersToAnalize.erase(numbersToAnalize.begin());

        numbersKnown.insert(number);

        for (auto&& op : operations)
        {
            auto newValue = op.func(number);
            if (numbersKnown.contains(newValue)) { continue; }

            if (newValue >= 10000) { continue; }

            numbersToAnalize.push_back(newValue);
        }
    }

    long long result = 0;
    for (auto v : numbersKnown)
    {
        result += v;
    }
    return result;
}

void day5()
{
    auto operations = day5_GetOperations("./input/day5.txt");

    long long partA = day5_PartA(operations, 3);
    std::cout << "day5 => " << partA << "\n";


    long long partB = day5_partB(operations);
    std::cout << "day5_B => " << partB << "\n";

}

int main()
{
    //day1();
    //day2();
    //day3();
    //day4();
    day5();
  
}

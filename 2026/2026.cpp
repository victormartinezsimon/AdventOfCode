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
#include "Day7.h"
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

int day6A(const std::map<int, std::vector<int>>& nodes, std::map<int, int> countNeightbours)
{
    std::vector<int> nodesToInvestigate;

    for (auto kvp : countNeightbours)
    {
        if (kvp.second <= 2)
        {
            nodesToInvestigate.push_back(kvp.first);
        }
    }

    while (nodesToInvestigate.size() != 1)
    {
        auto id = nodesToInvestigate[0];
        nodesToInvestigate.erase(nodesToInvestigate.begin());

        auto neightbours = nodes.at(id);

        for (auto n : neightbours)
        {
            countNeightbours[n]--;
            if (countNeightbours[n] == 2)
            {
                nodesToInvestigate.push_back(n);
            }
        }
    }
    return nodesToInvestigate[0];
}

void day6ParseFile(const std::string& str, std::map<int, std::vector<int>>& nodes, std::map<int, int>& countNeightbours)
{
    auto fileTxt = ReadFile(str);
    for (auto l : fileTxt)
    {
        auto ids = split(l, "-");
        int id = atoi(ids[0].c_str());
        auto neightbours = split(ids[1], ",");

        for (auto n : neightbours)
        {
            int idNeightbour = atoi(n.c_str());
            nodes[idNeightbour].push_back(id);
            nodes[id].push_back(idNeightbour);
            countNeightbours[idNeightbour]++;
            countNeightbours[id]++;
        }
    }
}

std::map<int, int> day6GetRingInformation(const std::map<int, std::vector<int>>& nodes)
{
    std::map<int, int> result;
   
    std::vector<int> nodesToAnalize;

    for (auto kvp : nodes)
    {
        if (kvp.second.size() <= 3)
        {
            result[kvp.first] = 0;
        }

        if (kvp.second.size() == 2)
        {
            nodesToAnalize.push_back(kvp.first);
        }
    }

    std::set<int> nodesAnalyzed;
    while (!nodesToAnalize.empty())
    {
        auto n = nodesToAnalize[0];
        nodesToAnalize.erase(nodesToAnalize.begin());

        if (nodesAnalyzed.contains(n)) { continue; }

        nodesAnalyzed.insert(n);

        for (auto neightbour : nodes.at(n))
        {
            if (nodesAnalyzed.contains(neightbour)) { continue; }
            if (!result.contains(neightbour))
            {
                result[neightbour] = result[n] + 1;
            }

            nodesToAnalize.push_back(neightbour);
        }
    }

    return result;
}

void day6BuildNextRow(const std::map<int, std::vector<int>>& nodes, const std::map<int, int>& rings, int startIdx, std::vector<std::vector<int>>& board, int& nextNode)
{
    auto neightBoursStart = nodes.at(startIdx);

    auto n840 = nodes.at(840);
    auto n883 = nodes.at(883);

    int nextIdx = -1;
    for (auto n : neightBoursStart)
    {
        if (board.back()[0] == n) { continue; }
        if (rings.at(n) == 0) { nextNode = n; continue; }
        nextIdx = n;;
    }

    std::vector<int> nextRow;
    nextRow.push_back(startIdx);

    while (nextIdx != -1)
    {
        nextRow.push_back(nextIdx);

        if (rings.at(nextIdx) == 0) { break; }

        auto neightBours = nodes.at(nextIdx);
        int arrayIdx = nextRow.size();
        auto topNeightbours = nodes.at(board.back()[arrayIdx]);

        //    T
        // I  N

        for (auto n : neightBours)
        {
            if (std::find(topNeightbours.begin(), topNeightbours.end(), n) != topNeightbours.end())
            {
                if (std::find(board.back().begin(), board.back().end(), n) != board.back().end()) { continue; }
                nextIdx = n;
                break;
            }
        }
    }

    board.push_back(nextRow);

}

std::map<int, std::pair<int, int>> day6BuildCoordinates(const std::map<int, std::vector<int>>& nodes, const std::map<int, int>& rings)
{
    int startNode = -1;
    for (auto kvp : nodes)
    {
        if (kvp.second.size() == 2)
        {
            startNode = kvp.first;
            break;
        }
    }

    std::vector<std::vector<int>> board;

    //build row0
    int nodeIdx0 = nodes.at(startNode)[0];

    std::vector<int> row0;
    row0.push_back(startNode);

    while (nodeIdx0 != -1)
    {
        row0.push_back(nodeIdx0);
        if (nodes.at(nodeIdx0).size() == 2) { break; }
        auto neigthbours = nodes.at(nodeIdx0);
        nodeIdx0 = -1;
        for (auto n : neigthbours)
        {
            if (rings.at(n) != 0) { continue; }
            if (row0[row0.size()-2] == n) { continue; }//previous one
            nodeIdx0 = n;
            break;
        }
    }
    board.push_back(row0);

    int currentIdx = nodes.at(startNode)[1];
    while (currentIdx != -1)
    {
        int nextIdx = -1;;
        day6BuildNextRow(nodes, rings, currentIdx, board, nextIdx);

        currentIdx = nextIdx;

        if (nodes.at(nextIdx).size() == 2)
        {
            break;
        }
    }

    int idxLast = currentIdx;
    std::vector<int> lastRow;
    lastRow.push_back(idxLast);

    if (nodes.at(idxLast)[0] != board.back()[0])
    {
        idxLast = nodes.at(idxLast)[0];
    }
    else
    {
        idxLast = nodes.at(idxLast)[1];
    }

    while (idxLast != -1)
    {
        lastRow.push_back(idxLast);

        if (nodes.at(idxLast).size() == 2) { break; }

        for (auto n : nodes.at(idxLast))
        {
            if (rings.at(n) != 0) { continue; }
            if (lastRow[lastRow.size() - 2] == n) { continue; }//previous one
            idxLast = n;
            break;
        }

    }
    board.push_back(lastRow);

    std::map<int, std::pair<int, int>> result;

    for (int row = 0; row < board.size(); ++row)
    {
        for (int col = 0; col < board[row].size(); ++col)
        {
            result[board[row][col]] = { row, col };
        }
    }

    return result;
}

float day6GetDistances2(const std::map<int, std::pair<int, int>>& dist, int idx1, int idx2)
{
    auto p0 = dist.at(idx1);
    auto p1 = dist.at(idx2);

    int deltaX = p0.first - p1.first;
    int deltaY = p0.second - p1.second;

    return sqrt(deltaX * deltaX + deltaY * deltaY);

}

std::pair<float, float> day6B(const std::map<int, std::vector<int>>& nodes, const std::vector<std::pair<int, int>>& newCoordinates, int idObjective)
{
    auto ring = day6GetRingInformation(nodes);

    auto indexes = day6BuildCoordinates(nodes, ring);
    float d0 = day6GetDistances2(indexes, idObjective, 1); std::cout << "d0 = " << d0 << "\n";
    float d1 = day6GetDistances2(indexes, idObjective, 2); std::cout << "d1 = " << d1 << "\n";
    float d2 = day6GetDistances2(indexes, idObjective, 3); std::cout << "d2 = " << d2 << "\n";

    float A = 2 * (newCoordinates[1].first - newCoordinates[0].first);//2*(x2-x1)
    float B = 2 * (newCoordinates[1].second - newCoordinates[0].second);//2*(y2-y1)
    float D = 2 * (newCoordinates[2].first - newCoordinates[1].first);//2*(x3-x2)
    float E = 2 * (newCoordinates[2].second - newCoordinates[1].second);//2*(y3-y2)
    float C = (d0 * d0)
                - (d1 * d1) 
                - (newCoordinates[0].first * newCoordinates[0].first) 
                + (newCoordinates[1].first * newCoordinates[1].first) 
                - (newCoordinates[0].second * newCoordinates[0].second) 
                + (newCoordinates[1].second * newCoordinates[1].second);

    float F = (d1 * d1)
        - (d2 * d2)
        - (newCoordinates[1].first * newCoordinates[1].first)
        + (newCoordinates[2].first * newCoordinates[2].first)
        - (newCoordinates[1].second * newCoordinates[1].second)
        + (newCoordinates[2].second * newCoordinates[2].second);

    float X = (C * E - F * B) / (A * E - B * D);
    float Y = (A * F - C * D) / (A * E - B * D);

    return { X, Y };
}

void day6()
{
    std::map<int, std::vector<int>> nodes;
    std::map<int, int> countNeightbours;

    day6ParseFile("./input/day6.txt", nodes, countNeightbours);

    auto valueA = day6A(nodes, countNeightbours);

    std::cout << "day6 =>" << valueA << "\n";

    auto valueB = day6B(nodes, { { 47,30 },{ 29,59 },{ 56,35 } }, 2026);
    //auto valueB = day6B(nodes, { { 11,20 },{ 10,22 },{ 12,20 } }, 7);

    std::cout << "day6_B => " << valueB.first<< "," << valueB.second << "\n";
}

void day7()
{
    auto fileTxt = ReadFile("./input/day7.txt");

    std::map<std::string, std::vector<DAY7::day7_node>> nodes;
    std::map<std::string, std::pair<long long, long long>> positions;

    DAY7::parseFile(fileTxt, nodes);

    auto partA = DAY7::partA(nodes);

    std::cout << "day7 => " << partA.first << "," << partA.second << "\n";

    DAY7::GITHUB_SOLVER::partBGithub("./input/day7.txt");
}

std::string day8A(const std::string& fileName)
{
    auto fileTxt = ReadFile(fileName);

    std::string seed = split(fileTxt[0], " ")[1];
    int start = atoi(split(fileTxt[1], " ")[2].c_str());
    int lenght = atoi(split(fileTxt[2], " ")[2].c_str());


    std::string str = seed;
    int currentSize = 1;
    while (str.size() < start + lenght)
    {
        auto subStr = str.substr(currentSize - 1, currentSize);

        std::reverse(subStr.begin(), subStr.end());

        str = str + subStr;
        ++currentSize;
    }

    auto partA = str.substr(start - 1, lenght);

    std:cout << "day8 => " << partA << "\n";

    return str;
}

char day8GetCharInPosition(long long position, const std::string& seed)
{
    int seedSize = seed.size();

    if (position < seedSize)
    {
        return seed[position];
    }



    //position = #seed + acum + extra
    //if we ignore extra: position = #seed + acum
    //and acum = (I * (I+1))/2 
    //so I^2 +I - (2*Pos - 2*#seed) = 0;
    long long iteration = (-1 + sqrt((position - seedSize) * 8 + 1) )/ 2;

    //now, as we now the iteration
    long long acum = (iteration * (iteration + 1)) / 2;
    long long extra = position - seedSize - acum;

    //and as know this was set on iteration I
    long long originalPosition = iteration + (iteration - extra);

    return day8GetCharInPosition(originalPosition, seed);
}

void day8B(const std::string& fileName)
{
    auto fileTxt = ReadFile(fileName);

    std::string seed = split(fileTxt[0], " ")[1];
    long long start = atoi(split(fileTxt[1], " ")[2].c_str()) + 100000000000000;
    int lenght = atoi(split(fileTxt[2], " ")[2].c_str());

    std::string solution = "";
    for (int i = 0; i < lenght; ++i)
    {
        solution += day8GetCharInPosition(start + i -1, seed);
    }

    std::cout << "day8_B => " << solution << "\n";
}

void day8()
{
    auto str = day8A("./input/day8.txt");
    day8B("./input/day8.txt");
}

struct day9Node
{
    int row;
    int col;
    std::set<char> availableDirections;

    bool operator>(const day9Node& other) const {
        if (availableDirections.size() != other.availableDirections.size())
            return availableDirections.size() > other.availableDirections.size();
        if (row != other.row) return row > other.row;
        return col > other.col;
    }
};

using Day9List = std::priority_queue<day9Node, std::vector<day9Node>, std::greater<day9Node>>;

std::set<char> day9GetAvailableDirections(const std::vector<std::string>& board, int row, int col)
{

    std::map<Directions, std::set<char>> validConexions =
    {
        { Directions::EAST,{ '.','-', 'J', '7' } },
        { Directions::WEST,{ '.', '-', 'F', 'L' } },
        { Directions::NORTH,{ '.','|', 'F', '7' } },
        { Directions::SOUTH,{ '.', '|', 'J', 'L' } }
    };


    std::map<char, std::set<Directions>> directionsToCheck =
    {
        { '-',{ Directions::EAST, Directions::WEST } },
        { '|',{ Directions::NORTH, Directions::SOUTH } },
        { 'J',{ Directions::NORTH, Directions::WEST } },
        { '7',{ Directions::SOUTH, Directions::WEST } },
        { 'F',{ Directions::SOUTH, Directions::EAST } },
        { 'L',{ Directions::NORTH, Directions::EAST } },
    };


    std::set<char> toReturn;

    int width = board[0].size();
    int height = board.size();

    for (auto kvp : directionsToCheck)
    {
        char cToAdd = kvp.first;
        auto directionsMandatory = kvp.second;
        
        bool valid = true;
        for (auto dir : all4Directions())
        {
            auto nextPos = getNextPosition(row, col, dir);

            char valueInPosition = insideField(nextPos, width, height) ? board[nextPos.first][nextPos.second] : '#';

            if (directionsMandatory.contains(dir))
            {
                //here, in the direction, the valueInPosition should be in the list
                valid &= (validConexions[dir].contains(valueInPosition));
            }
            else
            {
                if (valueInPosition == '.') { continue; }
                //here, in the direction, the valueIn Position should't be in the list
                valid &= !(validConexions[dir].contains(valueInPosition));
            }
        }

        if (valid)
        {
            toReturn.insert(cToAdd);
        }
    }

    return toReturn;
}

void day9Wave(std::vector<std::string>& board)
{
    int width = board[0].size();
    int height = board.size();

    Day9List nodesToInvestigate;
    //fill
    for (int row = 0; row < height; ++row)
    {
        for (int col = 0; col < width; ++col)
        {
            if (board[row][col] != '.') { continue; }

            auto dirs = day9GetAvailableDirections(board, row, col);
            nodesToInvestigate.push({row, col, dirs});
        }
    }

    while (!nodesToInvestigate.empty())
    {
        auto node = nodesToInvestigate.top();
        nodesToInvestigate.pop();

        if (node.availableDirections.size() == 1)
        {
            char c = *node.availableDirections.begin();

            board[node.row][node.col] = c;

            for (auto dir : all4Directions())
            {
                auto nextPos = getNextPosition(node.row, node.col, dir);
                if (insideField(nextPos, width, height))
                {
                    if (board[nextPos.first][nextPos.second] != '.') { continue; }
                    auto dirs = day9GetAvailableDirections(board, nextPos.first, nextPos.second);
                    nodesToInvestigate.push({ nextPos.first, nextPos.second, dirs });
                }
            }
        }
    }
}

bool day9BoardFull(const std::vector<std::string>& board)
{
    for (auto row : board)
    {
        for (auto c : row)
        {
            if (c == '.') 
            { 
                return false; 
            }
        }
    }
    return true;
}

bool day9BoardIsLoop(const std::vector<std::string>& board, int totalObstacles, int startRow, int startCol)
{
    std::set<std::pair<int, int>> visited;

    int max = board[0].size() * board.size() -  totalObstacles;

    std::vector<std::pair<int, int>> nodesToInvestigate;
    nodesToInvestigate.push_back({ startRow, startCol });

    while (!nodesToInvestigate.empty())
    {
        auto node = nodesToInvestigate[0];
        nodesToInvestigate.erase(nodesToInvestigate.begin());

        auto c = board[node.first][node.second];
        visited.insert(node);

        std::vector<Directions> newDirs;
        switch (c)
        {
        case '-': newDirs.push_back(Directions::EAST); newDirs.push_back(Directions::WEST); break;
        case '|': newDirs.push_back(Directions::NORTH); newDirs.push_back(Directions::SOUTH); break;
        case 'J': newDirs.push_back(Directions::NORTH); newDirs.push_back(Directions::WEST); break;
        case '7': newDirs.push_back(Directions::SOUTH); newDirs.push_back(Directions::WEST); break;
        case 'F': newDirs.push_back(Directions::EAST); newDirs.push_back(Directions::SOUTH); break;
        case 'L': newDirs.push_back(Directions::EAST); newDirs.push_back(Directions::NORTH); break;
        }

        for (auto dir : newDirs)
        {
            auto newPos = getNextPosition(node, dir);
            if (!visited.contains(newPos))
            {
                if (board[newPos.first][newPos.second] == '.') { return true; }

                nodesToInvestigate.push_back(newPos);
            }
        }
    }
    return visited.size() == max;
}


bool day9BoardIsLoop_old(const std::vector<std::string>& board, int totalObstacles)
{
    std::set<std::pair<int, int>> visited;

    std::pair<int, int> currentPosition{ 0,0 };

    bool continueSearching = true;

    int max = board[0].size() * board.size() - totalObstacles;

    while (continueSearching)
    {
        auto c = board[currentPosition.first][currentPosition.second];
        visited.insert(currentPosition);

        std::vector<Directions> newDirs;
        switch (c)
        {
        case '-': newDirs.push_back(Directions::EAST); newDirs.push_back(Directions::WEST); break;
        case '|': newDirs.push_back(Directions::NORTH); newDirs.push_back(Directions::SOUTH); break;
        case 'J': newDirs.push_back(Directions::NORTH); newDirs.push_back(Directions::WEST); break;
        case '7': newDirs.push_back(Directions::SOUTH); newDirs.push_back(Directions::WEST); break;
        case 'F': newDirs.push_back(Directions::EAST); newDirs.push_back(Directions::SOUTH); break;
        case 'L': newDirs.push_back(Directions::EAST); newDirs.push_back(Directions::NORTH); break;
        }

        bool changePosition = false;
        for (auto dir : newDirs)
        {
            auto newPos = getNextPosition(currentPosition, dir);
            if (!visited.contains(newPos))
            {
                currentPosition = newPos;
                changePosition = true;
                break;
            }
        }
        if (currentPosition.first == 0 && currentPosition.second == 0)
        {
            break;
        }

        if (!changePosition)
        {
            break;
        }
    }
    return visited.size() == max;
}

bool day9BRecursive(std::vector<std::string>& board, Day9List nodesToInvestigate, int width, int height, int totalObstacles, std::vector<std::string>& result)
{
    day9Node node;
    while (!nodesToInvestigate.empty())
    {
        node = nodesToInvestigate.top();
        nodesToInvestigate.pop();

        if (board[node.row][node.col] == '.')
        {
            break;
        }
    }

    if (nodesToInvestigate.empty())
    {
        if (day9BoardFull(board) && day9BoardIsLoop_old(board, totalObstacles))
        {
            result = board;
            return true;
        }
        return false;
    }

    for (auto option : node.availableDirections)
    {
        board[node.row][node.col] = option;

        bool loopValid = day9BoardIsLoop(board, totalObstacles, node.row, node.col);

        if (loopValid)
        {
            std::vector<day9Node> newNodes;

            for (auto dir : all4Directions())
            {
                auto newPos = getNextPosition(node.row, node.col, dir);
                if (insideField(newPos, width, height))
                {
                    if (board[newPos.first][newPos.second] != '.') { continue; }

                    auto newPosibilities = day9GetAvailableDirections(board, newPos.first, newPos.second);

                    if (!newPosibilities.empty())
                    {
                        newNodes.push_back({ newPos.first, newPos.second, newPosibilities });
                    }
                }
            }

            if (!newNodes.empty())
            {
                Day9List newNodesToInvestigate = nodesToInvestigate;
                for (auto n : newNodes)
                {
                    newNodesToInvestigate.push(n);
                }
                bool finded = day9BRecursive(board, newNodesToInvestigate, width, height, totalObstacles, result);
                if (finded)
                {
                    return true;
                }
            }

            else
            {
                bool finded = day9BRecursive(board, nodesToInvestigate, width, height, totalObstacles, result);
                if (finded)
                {
                    return true;
                }
            }
        }
        
        board[node.row][node.col] = '.';
    }
    return false;
}

long long day9GetScoreA(const std::vector<std::string>& board)
{
    int width = board[0].size();
    int height = board.size();

    long long result = 0;

    for (int row = 0; row < height; ++row)
    {
        for (int col = 0; col < width; ++col)
        {
            auto c = board[row][col];

            auto valuePosition = (1 + row + (col * 1000));

            switch (c)
            {
            case '|': result += valuePosition * 2; break;
            case '-': result += valuePosition * 3; break;
            case 'F': result += valuePosition * 5; break;
            case '7': result += valuePosition * 7; break;
            case 'L': result += valuePosition * 11; break;
            case 'J': result += valuePosition * 13; break;
            }
        }
    }
    return result;
}

void day9B(std::vector<std::string>& board)
{
    int width = board[0].size();
    int height = board.size();

    Day9List nodesToInvestigate;
    int totalObstacles = 0;
    //fill
    for (int row = 0; row < height; ++row)
    {
        for (int col = 0; col < width; ++col)
        {
            if (board[row][col] == '#') { ++totalObstacles; }
            if (board[row][col] != '.') { continue; }

            auto dirs = day9GetAvailableDirections(board, row, col);
            if (dirs.size() < 4)
            {
                nodesToInvestigate.push({ row, col, dirs });
            }
        }
    }

    std::vector<std::string> result;
    day9BRecursive(board, nodesToInvestigate, width, height, totalObstacles, result);

    board = result;
}

void day9()
{
    
    auto board = ReadFile("./input/day9.txt");

    day9Wave(board);

    auto partA = day9GetScoreA(board);
    std::cout << "Day 9 => " << partA << "\n";

    day9B(board);
    auto partB = day9GetScoreA(board);
    std::cout << "Day 9_B => " << partB << "\n";
}

int main()
{
    //day1();
    //day2();
    //day3();
    //day4();
    //day5();
    //day6();
    //day7();
    //day8();
    day9();
}

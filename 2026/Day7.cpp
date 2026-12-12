#include "Day7.h"
#include <set>
#include <algorithm>
#include <cmath>
#include <iostream>
#include <map>
#include <optional>
#include <random>
#include <string>
#include <utility>
#include <vector>
#include <regex>
#include <unordered_map>
#include <fstream>
#include <sstream>
#include "matrix.hpp"


namespace DAY7
{
    void parseFile(const std::vector<std::string>& fileTxt, std::map<std::string, std::vector<day7_node>>& nodes)
    {
        for (auto f : fileTxt)
        {
            auto ids = split(f, "is");
            auto id = ids[0];
            auto description = ids[1];

            day7_node node;
            node.id = trim_copy(id);

            if (description.find("at") != string::npos)
            {
                auto position = split(description, "at")[1];
                auto coords = split(position, ",");
                node.x = atoll(coords[0].c_str());
                node.y = atoll(coords[1].c_str());
                node.type = day7_type::DIRECT;
            }
            else
            {
                if (description.find("from") != string::npos)
                {
                    auto position = split(description, "from")[0];
                    auto coords = split(position, ",");
                    auto idDest = split(description, "from")[1];
                    node.x = atoll(coords[0].c_str());
                    node.y = atoll(coords[1].c_str());
                    node.id1 = trim_copy(idDest);
                    node.type = day7_type::REFERENCE;
                }
                else
                {
                    if (description.find("between") != string::npos)
                    {
                        auto allIds = split(description, "between")[1];
                        node.id1 = trim_copy(split(allIds, "and")[0]);
                        node.id2 = trim_copy(split(allIds, "and")[1]);
                        node.type = day7_type::BETWEEN;
                    }
                }
            }
            nodes[node.id].push_back(node);

           
        }
    }

    void addExtraNodes(std::map<std::string, std::vector<day7_node>>& nodes)
    {
        std::vector<std::string> keys;
        for (auto kvp : nodes)
        {
            keys.push_back(kvp.first);
        }

        for(auto key : keys)
        {
            auto nodeData = nodes[key];
            
            for (auto node : nodeData)
            {
                if (node.type == day7_type::REFERENCE)
                {
                    day7_node other;
                    other.type = day7_type::REFERENCE_INVERSE;
                    other.id = node.id1;
                    other.id1 = node.id;
                    other.x = -node.x;
                    other.y = -node.y;

                    nodes[other.id].push_back(other);
                }
                if (node.type == day7_type::BETWEEN)
                {
                    day7_node other1;
                    other1.type = day7_type::BETWEEN_INVERSE;
                    other1.id = node.id1;
                    other1.id1 = node.id;
                    other1.id2 = node.id2;
                    nodes[other1.id].push_back(other1);

                    day7_node other2;
                    other2.type = day7_type::BETWEEN_INVERSE;
                    other2.id = node.id2;
                    other2.id1 = node.id;
                    other2.id2 = node.id1;
                    nodes[other2.id].push_back(other2);
                }
            }
        }
    }

    std::pair<long long, long long> partA(const  std::map<std::string, std::vector<day7_node>>& nodes )
    {
        std::map<std::string, std::pair<long long, long long>> positions;
        std::stack<std::string> toAnalyze;

        toAnalyze.push("SHOVEL");
        while (!toAnalyze.empty())
        {
            auto top = toAnalyze.top();
            toAnalyze.pop();
            auto node = nodes.at(top)[0];
            //for (auto node : nodeData)
            {
                auto type = node.type;
                if (type == day7_type::DIRECT)
                {
                    positions[node.id] = { node.x, node.y };
                    continue;
                }
                if (type == day7_type::REFERENCE)
                {
                    if (positions.contains(node.id1))
                    {
                        auto x = node.x + positions[node.id1].first;
                        auto y = node.y + positions[node.id1].second;
                        positions[node.id] = { x,y };
                    }
                    else
                    {
                        toAnalyze.push(top);
                        toAnalyze.push(node.id1);
                    }
                    continue;
                }
                if (type == day7_type::BETWEEN)
                {
                    if (positions.contains(node.id1) && positions.contains(node.id2))
                    {
                        auto pos1 = positions[node.id1];
                        auto pos2 = positions[node.id2];

                        auto x = (pos1.first + pos2.first) / 2;
                        auto y = (pos1.second + pos2.second) / 2;

                        positions[node.id] = { x,y };
                    }
                    else
                    {
                        toAnalyze.push(top);
                        toAnalyze.push(node.id1);
                        toAnalyze.push(node.id2);
                    }
                    continue;
                }
            }
        }
        return positions["SHOVEL"];
    }

    bool solveDirect(const std::map<std::string, std::pair<long long, long long>>& positions, const day7_node& node, std::pair<long long, long long>& value)
    {
        value = { node.x, node.y };
        return true;
    }

    bool solveBetween(const std::map<std::string, std::pair<long long, long long>>& positions, const day7_node& node, std::pair<long long, long long>& value)
    {
        if (!positions.contains(node.id1) || !positions.contains(node.id2))
        {
            return false;
        }
        auto pos1 = positions.at(node.id1);
        auto pos2 = positions.at(node.id2);

        auto x = (pos1.first + pos2.first) / 2;
        auto y = (pos1.second + pos2.second) / 2;

        value = { x,y };
        return true;
    }

    bool solveReference(const std::map<std::string, std::pair<long long, long long>>& positions, const day7_node& node, std::pair<long long, long long>& value)
    {
        if (!positions.contains(node.id1))
        {

            return false;
        }
        auto x = node.x + positions.at(node.id1).first;
        auto y = node.y + positions.at(node.id1).second;
        value = { x,y };
        return true;
    }

    bool solveBetweenInverse(const std::map<std::string, std::pair<long long, long long>>& positions, const day7_node& node, std::pair<long long, long long>& value)
    {
        if (!positions.contains(node.id1) || !positions.contains(node.id2))
        {
            return false;
        }

        auto pos1 = positions.at(node.id1);//node in the middle
        auto pos2 = positions.at(node.id2);//node in the other part

        int diffX = pos2.first - pos1.first;
        int diffY = pos2.second - pos1.second;

        //P?  
        //    P1  
        //        P2
        auto x = pos1.first - diffX;
        auto y = pos1.second - diffY;
        value = { x, y };
        return true;
    }

    bool tryToSolve(const std::map<std::string, std::pair<long long, long long>>& positions, const day7_node& node, std::pair<long long, long long>& value)
    {
        switch (node.type)
        {
        case DAY7::day7_type::DIRECT: return solveDirect(positions, node, value);
        case DAY7::day7_type::BETWEEN: return solveBetween(positions, node, value);
        case DAY7::day7_type::BETWEEN_INVERSE: return solveBetweenInverse(positions, node, value);
        case DAY7::day7_type::REFERENCE: return solveReference(positions, node, value);
        case DAY7::day7_type::REFERENCE_INVERSE: return solveReference(positions, node, value);
        }
    }

    struct partBStackElement
    {
        std::string nodeID;
        std::vector<std::string> precedences;
    };

    bool canAddToStack(const std::vector<std::string>& precedences, std::string nodeID)
    {
        return std::find(precedences.begin(), precedences.end(), nodeID) == precedences.end();
    }

    void partBSolverStack(const  std::map<std::string, std::vector<day7_node>>& nodes, std::map<std::string, std::pair<long long, long long>>& positions, const partBStackElement& currentNode)
    {
        if (positions.contains(currentNode.nodeID))
        {
            return;
        }
        auto nodeData = nodes.at(currentNode.nodeID);

        for (auto operation : nodeData)
        {
            auto type = operation.type;

            std::pair<long long, long long> valueToAdd;
            if (tryToSolve(positions, operation, valueToAdd))
            {
                positions[currentNode.nodeID] = valueToAdd;
                std::cout << currentNode.nodeID << " added in stack(directo):" << positions.size() << "\n";
                return;
            }

            //something new
            if (type == day7_type::REFERENCE || type == day7_type::REFERENCE_INVERSE)
            {
                if (canAddToStack(currentNode.precedences, operation.id1))
                {
                    partBStackElement newElement;
                    newElement.nodeID = operation.id1;
                    newElement.precedences = currentNode.precedences;
                    newElement.precedences.push_back(currentNode.nodeID);

                    partBSolverStack(nodes, positions, newElement);

                    if (tryToSolve(positions, operation, valueToAdd))
                    {
                        positions[currentNode.nodeID] = valueToAdd;
                        std::cout << currentNode.nodeID << " add in stack(reference):" << positions.size() << "\n";
                        return;
                    }
                }
            }

            if (type == day7_type::BETWEEN || type == day7_type::BETWEEN_INVERSE)
            {
                if (canAddToStack(currentNode.precedences, operation.id1) && canAddToStack(currentNode.precedences, operation.id2))
                {
                    partBStackElement newElement1;
                    newElement1.nodeID = operation.id1;
                    newElement1.precedences = currentNode.precedences;
                    newElement1.precedences.push_back(currentNode.nodeID);
                    partBSolverStack(nodes, positions, newElement1);


                    if (positions.contains(operation.id1))
                    {
                        partBStackElement newElement2;
                        newElement2.nodeID = operation.id2;
                        newElement2.precedences = currentNode.precedences;
                        newElement2.precedences.push_back(currentNode.nodeID);
                        partBSolverStack(nodes, positions, newElement2);

                        if (tryToSolve(positions, operation, valueToAdd))
                        {
                            positions[currentNode.nodeID] = valueToAdd;
                            std::cout << currentNode.nodeID << " add in stack(between):" << positions.size() << "\n";
                            return;
                        }
                    }
                }
            }
        }

    }

    std::pair<long long, long long> partBStack(const  std::map<std::string, std::vector<day7_node>>& nodes, std::map<std::string, std::pair<long long, long long>>& positions)
    {
        std::string key = "X";
        partBStackElement startElement;
        startElement.nodeID = key;

        positions.erase(key);

        partBSolverStack(nodes, positions, startElement);

        return { positions[key].first, positions[key].second };
    }

    void partBFindNewPositions(const std::map<std::string, std::vector<day7_node>>& nodes, std::map<std::string, std::pair<long long, long long >>& positions)
    {
        std::vector<std::string> toInvestigate;
        for (auto kvp : positions)
        {
            toInvestigate.push_back(kvp.first);
        }


        while (!toInvestigate.empty())
        {
            auto id = toInvestigate[0];
            toInvestigate.erase(toInvestigate.begin());

            auto node = nodes.at(id);

            for (auto operation : node)
            {
                auto type = operation.type;

                std::pair<long long, long long> valueToAdd;
                if (tryToSolve(positions, operation, valueToAdd))
                {
                    positions[id] = valueToAdd;
                    break;
                }
            }

            if (positions.contains(id))
            {
                for (auto operation : node)
                {
                    auto type = operation.type;
                    if (type == day7_type::REFERENCE_INVERSE || type == day7_type::REFERENCE)
                    {
                        if (!positions.contains(operation.id1))
                        {
                            toInvestigate.push_back(operation.id1);
                        }
                    }

                    if (type == day7_type::BETWEEN_INVERSE || type == day7_type::BETWEEN)
                    {
                        if (!positions.contains(operation.id1))
                        {
                            toInvestigate.push_back(operation.id1);
                        }

                        if (!positions.contains(operation.id2))
                        {
                            toInvestigate.push_back(operation.id2);
                        }
                    }
                }
            }
        }
    }

    std::pair<long long, long long> partBIncremental(const std::map<std::string, std::vector<day7_node>>& nodes)
    {
        std::map<std::string, std::pair<long long, long long>> positions;

        for (auto kvp : nodes)
        {
            for (auto elem : kvp.second)
            {
                if (elem.type == day7_type::DIRECT)
                {
                    positions[elem.id] = { elem.x, elem.y };
                }
            }
        }

        int lastCount = 0;
        while (lastCount != positions.size())
        {
            std::cout << lastCount << "\n";
            lastCount = positions.size();
            
            partBFindNewPositions(nodes, positions);
        }
        std::cout << lastCount << "\n";


        FILE* f;
        fopen_s(&f, "./day7.txt", "w");
        if (f != NULL)
        {
            for (auto kvp : positions)
            {
                fprintf(f, "%s,%lld,%lld\n", kvp.first.c_str(), kvp.second.first, kvp.second.second);
            }
            std::cout << "fichero generado\n";
            fclose(f);
        }

        return positions["X"];
    }

    struct partBNodePrint
    {
        std::string node;
        std::vector<std::string> precedences;
    };

    void partBPrintWithDepth(const std::map<std::string, std::vector<day7_node>>& nodes, const partBNodePrint& node, FILE* f, int depth, std::set<std::string>* written)
    {
        //if (written->contains(node.node)) { return; }
        //written->insert(node.node);

        std::string tabs = "";
        for (int i = 0; i < depth; ++i)
        {
            tabs += "\t";
        }

        std::string txt = tabs + node.node + ":";

        bool someDirect = false;
        for(int i = 0; i< nodes.at(node.node).size(); ++i)
        {
            auto operation = nodes.at(node.node)[i];
            std::string  newtxt = "(";
            auto type = operation.type;
            if (type == day7_type::DIRECT) { newtxt += "DIRECTO"; someDirect = true; }
            if (type == day7_type::REFERENCE_INVERSE || type == day7_type::REFERENCE) 
            { 
                if (std::find(node.precedences.begin(), node.precedences.end(), operation.id1) == node.precedences.end())
                {
                    newtxt += operation.id1;
                }
            }
            if (type == day7_type::BETWEEN || type == day7_type::BETWEEN_INVERSE) 
            { 
                if ((std::find(node.precedences.begin(), node.precedences.end(), operation.id1) == node.precedences.end()) &&
                    (std::find(node.precedences.begin(), node.precedences.end(), operation.id2) == node.precedences.end()))
                {
                    newtxt += operation.id1 + " + " + operation.id2;
                }
            }

            newtxt += ")";

            if (nodes.at(node.node).size() > 1 && i + 1 < nodes.at(node.node).size())
            {
                newtxt += " || ";
            }
             txt += newtxt;
        }
            
        fprintf_s(f, "%s\n", txt.c_str());
        fflush(f);

        if (!someDirect)
        {
            for (auto operation : nodes.at(node.node))
            {
                auto type = operation.type;

                if (type == day7_type::REFERENCE_INVERSE || type == day7_type::REFERENCE)
                {
                    if (std::find(node.precedences.begin(), node.precedences.end(), operation.id1) == node.precedences.end())
                    {
                        partBNodePrint newNode;
                        newNode.node = operation.id1;
                        newNode.precedences = node.precedences;
                        newNode.precedences.push_back(node.node);
                        partBPrintWithDepth(nodes, newNode, f, depth + 1, written);
                    }

                }

                if (type == day7_type::BETWEEN || type == day7_type::BETWEEN_INVERSE)
                {
                    if ((std::find(node.precedences.begin(), node.precedences.end(), operation.id1) == node.precedences.end()) &&
                        (std::find(node.precedences.begin(), node.precedences.end(), operation.id2) == node.precedences.end()))
                    {
                        partBNodePrint newNode;
                        newNode.node = operation.id1;
                        newNode.precedences = node.precedences;
                        newNode.precedences.push_back(node.node);

                        partBPrintWithDepth(nodes, newNode, f, depth + 1, written);

                        newNode.node = operation.id2;
                        partBPrintWithDepth(nodes, newNode, f, depth + 1, written);
                    }
                }
            }
        }
    }

    void partBPrintAll(const std::map<std::string, std::vector<day7_node>>& nodes)
    {
        std::vector<std::string> toAnalyze;
        toAnalyze.push_back("X");

        FILE* f;
        fopen_s(&f, "./day7_desesperation.txt", "w");

        std::set<std::string> written;
        partBNodePrint startNode;
        startNode.node = "X";

        partBPrintWithDepth(nodes, startNode, f, 0, &written);
        fclose(f);

    }
   
    std::pair<long long, long long> partB(const std::map<std::string, std::vector<day7_node>>& nodes)
    {
        auto sol1 = partBIncremental(nodes);

        //partBPrintAll(nodes);
        //std::map<std::string, std::pair<long long, long long >> positions;
        //auto sol2 = partBStack(nodes, positions);
        return sol1;
    }

    //https://github.com/biggysmith/advent_of_code_2026/blob/master/src/day07/day7.cpp
    namespace GITHUB_SOLVER
    {
        struct pos_t { int x, y; };

        struct instruction_t {
            enum { at_op = 0, from_op, between_op } op;
            pos_t at_pos;
            pos_t from_pos;
            std::string at_label;
            std::string from_label;
            std::string between_a_label;
            std::string between_b_label;
        };

        using instructions_t = std::multimap<std::string, instruction_t>;

        instructions_t load_input(const std::string& file)
        {
            instructions_t ret;
            std::ifstream fs(file);
            std::string line;
            while (std::getline(fs, line)) {
                instruction_t in;
                char a[256], b[256], c[256];
                if (sscanf_s(line.c_str(), "%255s is at %d,%d", a, (unsigned)sizeof(a), &in.at_pos.x, &in.at_pos.y) == 3) {
                    in.op = instruction_t::at_op;
                }
                else if (sscanf_s(line.c_str(), "%255s is %d,%d from %255s", a, (unsigned)sizeof(a), &in.from_pos.x, &in.from_pos.y, b, (unsigned)sizeof(b)) == 4) {
                    in.op = instruction_t::from_op;
                    in.from_label = b;
                }
                else if (sscanf_s(line.c_str(), "%255s is between %255s and %255s", a, (unsigned)sizeof(a), b, (unsigned)sizeof(b), c, (unsigned)sizeof(c)) == 3) {
                    in.op = instruction_t::between_op;
                    in.between_a_label = b;
                    in.between_b_label = c;
                }
                ret.emplace(a, in);
            }
            return ret;
        }

        void partBGithub(const std::string& fileName)
        {
            auto instructions = GITHUB_SOLVER::load_input(fileName);

            std::map<std::string, int> label_index_map;

            for (auto& [label, ins] : instructions) {
                label_index_map.try_emplace(label, (int)label_index_map.size());

                switch (ins.op) {
                case GITHUB_SOLVER::instruction_t::at_op:
                    break;

                case GITHUB_SOLVER::instruction_t::from_op:
                    label_index_map.try_emplace(ins.from_label, (int)label_index_map.size());
                    break;

                case GITHUB_SOLVER::instruction_t::between_op:
                    label_index_map.try_emplace(ins.between_a_label, (int)label_index_map.size());
                    label_index_map.try_emplace(ins.between_b_label, (int)label_index_map.size());
                    break;
                }
            }

            using R = rational<long long>;

            int rows = (int)instructions.size();
            int cols = (int)label_index_map.size();

            matrix<R> A(rows, cols);

            std::vector<R> bx(rows);
            std::vector<R> by(rows);

            int r = 0;

            for (const auto& [label, ins] : instructions) {
                int i = label_index_map.at(label);

                switch (ins.op) {
                case GITHUB_SOLVER::instruction_t::at_op:
                    // p = (x, y)
                    A(r, i) = 1;
                    bx[r] = ins.at_pos.x;
                    by[r] = ins.at_pos.y;
                    break;

                case GITHUB_SOLVER::instruction_t::from_op:
                    // p = q + (dx, dy)
                    // p - q = (dx, dy)
                    A(r, i) += 1;
                    A(r, label_index_map.at(ins.from_label)) -= 1;
                    bx[r] = ins.from_pos.x;
                    by[r] = ins.from_pos.y;
                    break;

                case GITHUB_SOLVER::instruction_t::between_op:
                    // p = (q + r) / 2
                    // 2p - q - r = 0
                    A(r, i) += 2;
                    A(r, label_index_map.at(ins.between_a_label)) -= 1;
                    A(r, label_index_map.at(ins.between_b_label)) -= 1;
                    break;
                }

                r++;
            }

            auto Ax = augment(A, bx);
            auto Ay = augment(A, by);

            rref(Ax);
            rref(Ay);

            auto sx = extract_solution(Ax);
            auto sy = extract_solution(Ay);

            auto print_pos = [&](const std::string& label) {
                auto it = label_index_map.find(label);
                if (it == label_index_map.end()) {
                    return;
                }
                std::cout << "Day7_B => " <<(sx.particular[it->second].num / sx.particular[it->second].den) << "," << (sy.particular[it->second].num / sy.particular[it->second].den) << std::endl;
                };

            print_pos("X");
        }
    }
};
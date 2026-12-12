#pragma once

#include <vector>
#include <string>
#include <map>
#include <stack>
#include "utils.h"
#include <iostream>

namespace DAY7
{
    enum class day7_type
    {
        DIRECT, BETWEEN, REFERENCE, BETWEEN_INVERSE, REFERENCE_INVERSE
    };

    struct day7_node
    {
        std::string id;
        day7_type type;
        long long x;
        long long y;
        std::string id1;
        std::string id2;
    };

    void parseFile(const std::vector<std::string>& fileTxt, std::map<std::string, std::vector<day7_node>>& nodes);

    void addExtraNodes(std::map<std::string, std::vector<day7_node>>& nodes);

    std::pair<long long, long long> partA(const  std::map<std::string, std::vector<day7_node>>& nodes);
    std::pair<long long, long long> partB(const  std::map<std::string, std::vector<day7_node>>& nodes);

    namespace GITHUB_SOLVER
    {
        void partBGithub(const std::string& fileName);
    }
}
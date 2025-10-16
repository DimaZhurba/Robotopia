#include <filesystem>
#include <iostream>
#include <fstream>
#include <string>
#include "../include/json.hpp"

namespace fs = std::filesystem;
using json = nlohmann::json;

std::vector<std::string> FileToStrVector(std::string filename)
{
    std::ifstream ifs(filename, std::ios_base::in);
    std::string str;
    std::vector<std::string> strVector;
    if (ifs.is_open())
    {
        while (std::getline(ifs, str))
        {
            strVector.push_back(str);
        }
        ifs.close();
    }
    return strVector;
}

std::vector<std::string> NamesForState(const std::vector<std::string>& names, const std::string& state)
{
    std::vector<std::string> results;
    results.reserve(names.size());
    auto pred = [state](const std::string& item)
        {
            return state[0] == item[0];
        };

    auto nameIter = names.begin();
    while ((nameIter = std::find_if(nameIter, names.end(), pred)) != names.end())
    {
        results.push_back(*nameIter);
        ++nameIter;
    }

    return results;
}

int main()
{
    std::string strMaleNames = fs::current_path().string() + "\\MaleNames.txt";
    std::string strFemaleNames = fs::current_path().string() + "\\FemaleNames.txt";
    std::string jsonFilePath = fs::current_path().string() + "\\Robotopia.json";

    std::ifstream ifs(jsonFilePath, std::ios_base::in);
    json j;
    ifs >> j;

    auto states = j["States"].get<std::vector<std::string>>();
    auto maleNames = FileToStrVector(strMaleNames);
    auto femaleNames = FileToStrVector(strFemaleNames);

    srand(time(0));

    const int stateNum = rand() % states.size();
    auto state = states[stateNum];
    std::vector<std::string> relevantMaleNames = NamesForState(maleNames, state);
    std::vector<std::string> relevantFemaleNames = NamesForState(femaleNames, state);

    std::cout << "State: " << state << "\n\n";
    for (const auto& name : relevantMaleNames)
    {
        std::cout << "Hi, " << name << " from " << state << "!\n";
    }
    std::cout << "\n";
    for (const auto& name : relevantFemaleNames)
    {
        std::cout << "Hi, " << name << " from " << state << "!\n";
    }

    getchar();
    return 0;
}
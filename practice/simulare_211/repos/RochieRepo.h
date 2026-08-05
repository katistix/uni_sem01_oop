//
// Created by Paul Tal on 13/05/2026.
//

#ifndef SIMULARE_211_ROCHIEREPO_H
#define SIMULARE_211_ROCHIEREPO_H
#include <vector>
#include <iostream>

#include "../domain/Rochie.h"
using namespace std;

class RochieRepo
{
    string filepath;
    std::vector<Rochie> data;

    void load();
    void store();

public:
    RochieRepo(string filepath);
    ~RochieRepo() = default;

    // getters
    [[nodiscard]] const vector<Rochie>& getAll() const;

    bool rent(int id);


};


#endif //SIMULARE_211_ROCHIEREPO_H

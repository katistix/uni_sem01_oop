//
// Created by Paul Tal on 13/05/2026.
//

#ifndef SIMULARE_211_SERVICE_H
#define SIMULARE_211_SERVICE_H
#include <vector>

#include "../domain/Rochie.h"
#include "../repos/RochieRepo.h"


class Service
{
    RochieRepo &repo;

public:
    Service(RochieRepo &_repo): repo(_repo){}
    ~Service() = default;

    const vector<Rochie>& getAll() const;

    bool rent(int id) const;

    vector<Rochie> getSortedByPrice() const;
    vector<Rochie> getSortedBySize() const;
};


#endif //SIMULARE_211_SERVICE_H

//
// Created by Paul Tal on 20/05/2026.
//

#ifndef SIMULARE_OOP_CONSERVICE_H
#define SIMULARE_OOP_CONSERVICE_H
#include "../repo/ConRepo.h"

#include <vector>
#include <string>

using namespace  std;


class ConService
{
    ConRepo& repo;

public:
    ConService(ConRepo& _repo): repo(_repo){}
    ~ConService() = default;


    /*
     * returneaza o referinta la un vector cu toate consultatiile
     */
    [[nodiscard]] const vector<Consult>& getAll() const;
    /*
     * returneaza un vector nou care contine doar consultatiile care au fost matchuite
     */
    [[nodiscard]] vector<Consult> getSearchResult(string query) const;

    /*
     * cauta codul si returneaza pret*count
     * sau -1 daca nu exista codul
     */
    double getResult(string cod, int count) const;

};


#endif //SIMULARE_OOP_CONSERVICE_H

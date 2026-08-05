//
// Created by Paul Tal on 20/05/2026.
//

#ifndef SIMULARE_OOP_CONREPO_H
#define SIMULARE_OOP_CONREPO_H
#include <vector>

#include "../domain/Consult.h"

using namespace  std;

class ConRepo
{
    std::vector<Consult> data;

    string filepath;

    /*
     * incarca datele din fisierul din this.filepath in memorie
     */
    void load();
    /*
     * stocheaza in fisierul din this.filepath datele din memorie
     */
    void store() const;

public:

    ConRepo(string filepath);
    ~ConRepo() = default;

    const vector<Consult>& getAll() const;
};


#endif //SIMULARE_OOP_CONREPO_H

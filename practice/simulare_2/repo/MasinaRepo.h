//
// Created by Paul Tal on 18/05/2026.
//

#ifndef SIMULARE_2_MASINAREPO_H
#define SIMULARE_2_MASINAREPO_H
#include <vector>

#include "../domain/Masina.h"


class MasinaRepo
{
private:
    std::vector<Masina> masini;
    string filepath;


    void loadFromFile();
    void storeToFile() const;

public:
    MasinaRepo(string filepath);
    ~MasinaRepo() = default;

    [[nodiscard]] const vector<Masina>& getAll() const;
};

#endif //SIMULARE_2_MASINAREPO_H

//
// Created by Paul Tal on 18/05/2026.
//

#ifndef SIMULARE_2_MASINASERVICE_H
#define SIMULARE_2_MASINASERVICE_H

#include "../repo/MasinaRepo.h"

class MasinaService
{
    MasinaRepo &repo;

public:
    MasinaService(MasinaRepo &_repo): repo(_repo){};
    ~MasinaService() = default;

    [[nodiscard]] const vector<Masina>& getAll() const;
};


#endif //SIMULARE_2_MASINASERVICE_H

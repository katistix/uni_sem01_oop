//
// Created by Paul Tal on 18/05/2026.
//

#include "MasinaService.h"

const vector<Masina>& MasinaService::getAll() const
{
    return this->repo.getAll();
}

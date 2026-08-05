//
// Created by Paul Tal on 24/06/2026.
//

#include "RepoTractoare.h"

std::vector<Tractor> RepoTractoare::getAll()
{
    return tractors_;
}

void RepoTractoare::adaugaTractor(const Tractor& t)
{
    for (const auto& tractor: tractors_)
    {
        if (tractor.getId() == t.getId())
        {
            throw std::runtime_error("exista deja un tractor cu acest id");
        }
    }

    tractors_.push_back(t);
    saveToFile();
}

void RepoTractoare::scadeRoti(const int id)
{
    for (auto& tractor: tractors_)
    {
        if (tractor.getId() == id)
        {
            tractor.scadeRoti(2);
        }
    }

    saveToFile();
}

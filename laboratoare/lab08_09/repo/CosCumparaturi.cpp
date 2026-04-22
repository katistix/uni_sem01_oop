//
// Created by paultal on 20/04/2026.
//

#include "CosCumparaturi.h"


void CosCumparaturi::golire()
{
    this->produse.clear();
}

void CosCumparaturi::adauga(const Produs& produs)
{
    this->produse.emplace_back(produs);
}


const std::vector<Produs>& CosCumparaturi::getAll() const
{
    return this->produse;
}

double CosCumparaturi::getPretTotal() const
{
    double total = 0;
    for (const Produs& produs : this->produse)
    {
        total += produs.getPret();
    }

    return total;
}

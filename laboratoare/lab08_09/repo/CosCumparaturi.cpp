//
// Created by paultal on 20/04/2026.
//

#include "CosCumparaturi.h"
#include "../exceptions/RepositoryException.h"
#include <cstring>
#include <algorithm>

void CosCumparaturi::golire()
{
    this->produse.clear();
    notifyObservers();
}

void CosCumparaturi::adauga(const Produs& produs)
{
    this->produse.emplace_back(produs);
    notifyObservers();
}

void CosCumparaturi::stergeDupaNume(const char* nume)
{
    const auto it = std::find_if(this->produse.begin(), this->produse.end(), [nume](const Produs& produs)
    {
        return std::strcmp(produs.getNume(), nume) == 0;
    });

    if (it == this->produse.end())
    {
        throw RepositoryException("Nu exista produsul cu numele dat in cos!");
    }

    this->produse.erase(it);
    notifyObservers();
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

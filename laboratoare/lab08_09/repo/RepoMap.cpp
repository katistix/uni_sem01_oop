//
// Created by paultal on 29.04.2026.
//

#include "RepoMap.h"
#include "../exceptions/RepositoryException.h"

RepoMap::RepoMap(const double probabilitate) : probabilitate(probabilitate)
{
    if (probabilitate < 0 || probabilitate > 1)
    {
        throw RepositoryException("Probabilitatea trebuie sa fie intre 0 si 1!");
    }
}

void RepoMap::aruncaRandom() const
{
    std::uniform_real_distribution<double> dist(0.0, 1.0);
    if (dist(mt) < probabilitate)
    {
        throw RepositoryException("Eroare random in repository!");
    }
}

void RepoMap::add(const Produs& p)
{
    aruncaRandom();

    if (produse.find(p.getId()) != produse.end())
    {
        throw RepositoryException("Produsul cu acest ID exista deja!");
    }

    produse[p.getId()] = p;
}

void RepoMap::sterge(const int id)
{
    aruncaRandom();

    const auto it = produse.find(id);
    if (it == produse.end())
    {
        throw RepositoryException("Nu exista produsul cu id-ul dat!");
    }

    produse.erase(it);
}

void RepoMap::update(const Produs& p)
{
    aruncaRandom();

    const auto it = produse.find(p.getId());
    if (it == produse.end())
    {
        throw RepositoryException("Nu exista produsul cu id-ul dat!");
    }

    it->second = p;
}

const std::vector<Produs>& RepoMap::getAll() const
{
    aruncaRandom();

    produseVector.clear();
    for (const auto& pair : produse)
    {
        produseVector.push_back(pair.second);
    }

    return produseVector;
}

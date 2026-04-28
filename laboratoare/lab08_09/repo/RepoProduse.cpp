//
// Created by paultal on 02.04.2026.
//

#include "RepoProduse.h"
#include "../exceptions/RepositoryException.h"

void RepoProduse::add(const Produs& p)
{
    // find duplicate
    const auto it = std::ranges::find_if(this->produse, [&p](const Produs& existing){
        return existing.getId() == p.getId();
    });

    if (it != this->produse.end())
    {
            throw RepositoryException("Produsul cu acest ID exista deja!");
    }

    this->produse.emplace_back(p);
}

void RepoProduse::sterge(const int id)
{
    const auto it = std::ranges::find_if(produse,
                                   [id](const Produs& p) {
                                       return p.getId() == id;
                                   });

    if (it == this->produse.end())
    {
        throw RepositoryException("Nu exista produsul cu id-ul dat!");
    }

    produse.erase(it);
}

void RepoProduse::update(const Produs& p)
{
    const auto it = std::ranges::find_if(produse, [&](const Produs& existing)
    {
        return existing.getId() == p.getId();
    });

    if (it== this->produse.end())
    {
        throw RepositoryException("Nu exista produsul cu id-ul dat!");
    }

    *it = p; // actualizare informatii
}

const std::vector<Produs>& RepoProduse::getAll() const
{
    return this->produse;
}

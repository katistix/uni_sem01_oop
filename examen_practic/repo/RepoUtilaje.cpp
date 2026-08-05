//
// Created by Paul Tal on 26/06/2026.
//

#include "RepoUtilaje.h"

std::vector<Utilaj*> RepoUtilaje::getAll() const
{
    return utilaje_;
}

void RepoUtilaje::deleteById(int id)
{
    int index=-1;
    // cauta dupa id
    for (int i=0;i<utilaje_.size(); i++)
    {
        if (utilaje_[i]->get_id() == id)
        {
            index=i;
        }
    }

    if (index<0) throw std::runtime_error("utilajul nu a fost gasit");

    utilaje_.erase(utilaje_.begin() + index);
    saveToFile();
}

Utilaj* RepoUtilaje::getById(int id) const
{
    // cauta dupa id
    for (Utilaj* u : utilaje_)
    {
        if (u->get_id() == id) return u;
    }

    return nullptr; // daca nu a gasit

}

void RepoUtilaje::updateById(int id, const string& denumire, const string& tip, int cilindri)
{
    Utilaj* utilaj = getById(id);
    if (!utilaj) throw std::runtime_error("utilajul nu a fost gasit");

    utilaj->set_denumire(denumire);
    utilaj->set_tip(tip);
    utilaj->set_cilindri(cilindri);
    saveToFile();
}

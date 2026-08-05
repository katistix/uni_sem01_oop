//
// Created by Paul Tal on 26/06/2026.
//

#include "ServiceUtilaje.h"

#include <iostream>

std::vector<Utilaj*> ServiceUtilaje::getAll() const
{
    return  repo_->getAll();
}

void ServiceUtilaje::deleteById(int id)
{
    // vezi sa nu fie ultimul cu acest tip
    Utilaj* utilaj = repo_->getById(id);

    if (!utilaj) throw std::runtime_error("nu a fost gasit");

    int cate_cu_tip = 0;
    for (Utilaj* u : repo_->getAll())
    {
        if (u->get_tip() == utilaj->get_tip())
        {
            cate_cu_tip++;
        }
    }

    if (cate_cu_tip==1)
    {
        throw std::runtime_error("este ultimul de acest tip");
    }

    repo_->deleteById(id);
}

void ServiceUtilaje::updateById(int id, const string& denumire, const string& tip, int cilindri)
{
    repo_->updateById(id, denumire, tip, cilindri);
}

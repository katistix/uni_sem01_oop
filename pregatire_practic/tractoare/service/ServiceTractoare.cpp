//
// Created by Paul Tal on 24/06/2026.
//

#include "ServiceTractoare.h"

std::vector<Tractor> ServiceTractoare::getAllTractoare()
{
    return repo_->getAll();
}

void ServiceTractoare::adaugaTractor(const int id, const string& name, const string& tip, const int nrRoti)
{
    const Tractor t(id,name,tip,nrRoti);

    repo_->adaugaTractor(t);
}

void ServiceTractoare::scadeRoti(const int id)
{
    repo_->scadeRoti(id);
}

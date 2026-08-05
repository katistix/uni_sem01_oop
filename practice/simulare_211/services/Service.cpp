//
// Created by Paul Tal on 13/05/2026.
//

#include "Service.h"

const vector<Rochie>& Service::getAll() const
{
    return this->repo.getAll();
}

bool Service::rent(const int id) const
{
    return this->repo.rent(id);

}

vector<Rochie> Service::getSortedByPrice() const
{
    vector<Rochie> res = this->getAll();
    ranges::sort(res, [](const Rochie& r1, const Rochie& r2)
    {
        return r1.getPret() < r2.getPret();
    });
    return res;
}

vector<Rochie> Service::getSortedBySize() const
{
    vector<Rochie> res = this->getAll();
    ranges::sort(res, [](const Rochie& r1, const Rochie& r2)
    {
        return r1.getMarime() < r2.getMarime();
    });
    return res;
}

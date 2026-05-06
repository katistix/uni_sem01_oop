//
// Created by paultal on 29.04.2026.
//

#ifndef LAB09_REPOMAP_H
#define LAB09_REPOMAP_H

#include "RepoAbstract.h"
#include <map>
#include <random>

class RepoMap : public RepoAbstract
{
private:
    std::map<int, Produs> produse;
    mutable std::vector<Produs> produseVector;
    double probabilitate;
    mutable std::mt19937 mt{std::random_device{}()};

    void aruncaRandom() const;

public:
    explicit RepoMap(double probabilitate);

    void add(const Produs& p) override;
    void sterge(int id) override;
    void update(const Produs& p) override;
    [[nodiscard]] const std::vector<Produs>& getAll() const override;
};

#endif //LAB09_REPOMAP_H

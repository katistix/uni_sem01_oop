//
// Created by paultal on 29.04.2026.
//

#ifndef LAB09_REPOABSTRACT_H
#define LAB09_REPOABSTRACT_H

#include <vector>
#include "../domain/Produs.h"

class RepoAbstract
{
public:
    RepoAbstract() = default;
    virtual ~RepoAbstract() = default;

    virtual void add(const Produs& p) = 0;
    virtual void sterge(int id) = 0;
    virtual void update(const Produs& p) = 0;
    [[nodiscard]] virtual const std::vector<Produs>& getAll() const = 0;
};

#endif //LAB09_REPOABSTRACT_H

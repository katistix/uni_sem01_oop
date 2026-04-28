//
// Created by paultal on 02.04.2026.
//

#ifndef LAB07_REPOPRODUSE_H
#define LAB07_REPOPRODUSE_H
#include <vector>
#include "../domain/Produs.h"


class RepoProduse
{
protected:
    std::vector<Produs> produse;
public:
    RepoProduse() = default;
    virtual ~RepoProduse() = default;

    virtual void add(const Produs &p);
    virtual void sterge(int id);
    virtual void update(const Produs &p);
    [[nodiscard]] const std::vector<Produs>& getAll() const;
};


#endif //LAB07_REPOPRODUSE_H

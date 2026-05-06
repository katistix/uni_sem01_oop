//
// Created by paultal on 02.04.2026.
//

#ifndef LAB07_REPOPRODUSE_H
#define LAB07_REPOPRODUSE_H
#include <vector>
#include "RepoAbstract.h"


class RepoProduse : public RepoAbstract
{
protected:
    std::vector<Produs> produse;
public:
    RepoProduse() = default;
    virtual ~RepoProduse() = default;

    void add(const Produs &p) override;
    void sterge(int id) override;
    void update(const Produs &p) override;
    [[nodiscard]] const std::vector<Produs>& getAll() const override;
};


#endif //LAB07_REPOPRODUSE_H

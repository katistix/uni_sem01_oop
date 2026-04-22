//
// Created by paultal on 20/04/2026.
//

#ifndef LAB8_9_COSCUMPARATURI_H
#define LAB8_9_COSCUMPARATURI_H

#include  "../domain/Produs.h"


class CosCumparaturi {
private:
    std::vector<Produs> produse;

public:
    void golire();
    void adauga(const Produs& produs);
    [[nodiscard]] const std::vector<Produs>& getAll() const;
    [[nodiscard]] double getPretTotal() const;

};



#endif //LAB8_9_COSCUMPARATURI_H

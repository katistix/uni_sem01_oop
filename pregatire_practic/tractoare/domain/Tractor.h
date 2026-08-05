//
// Created by Paul Tal on 24/06/2026.
//

#ifndef TRACTOARE_TRACTOR_H
#define TRACTOARE_TRACTOR_H
#include <string>

using std::string;

class Tractor
{
private:
    int id;
    string nume;
    string tip;
    int nrRoti;

public:
    Tractor(int id, const string& nume, const string& tip, int nr_roti)
        : id(id),
          nume(nume),
          tip(tip),
          nrRoti(nr_roti)
    {
    }

    // getters
    [[nodiscard]] int getId() const
    {
        return id;
    }

    [[nodiscard]] const string& getNume() const
    {
        return nume;
    }

    [[nodiscard]] const string& getTip() const
    {
        return tip;
    }

    [[nodiscard]] int getNrRoti() const
    {
        return nrRoti;
    }

    void scadeRoti(int cate)
    {
        nrRoti-=cate;
        if (nrRoti<0) nrRoti = 0;
    }
};


#endif //TRACTOARE_TRACTOR_H

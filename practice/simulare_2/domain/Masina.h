//
// Created by Paul Tal on 18/05/2026.
//

#ifndef SIMULARE_2_MASINA_H
#define SIMULARE_2_MASINA_H
#include <qlayoutitem.h>
#include <string>

using namespace std;

class Masina
{
private:
    string nr;
    string marca;
    int an;
    double pret;
    bool inchiriata;


public:
    Masina(const string& nr, const string& marca, int an, double pret, bool inchiriata)
        : nr(nr),
          marca(marca),
          an(an),
          pret(pret),
          inchiriata(inchiriata)
    {
    }

    ~Masina() = default; // default destructor


    // getters
    string getNumber() const;
    string getMarca() const;
    int getAn() const;
    double getPret() const;
    bool isInchiriata() const;

    // setters
    void setInchiriata(bool val);
};


#endif //SIMULARE_2_MASINA_H

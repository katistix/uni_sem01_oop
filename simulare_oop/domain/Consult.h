//
// Created by Paul Tal on 20/05/2026.
//

#ifndef SIMULARE_OOP_CONSULT_H
#define SIMULARE_OOP_CONSULT_H

#include <string>
#include <utility>
using namespace std;

class Consult
{
    string cod;
    string nume;
    string specie;
    string tip;
    double pret;

public:
    // Consult(string co, string denumire, int marime, double pret, bool disponibila): id{id}, denumire{denumire}, marime{marime}, pret{pret}, disponibila{disponibila}{};
    Consult(string  cod, string  nume, string  specie, string  tip, const double pret)
        : cod(std::move(cod)),
          nume(std::move(nume)),
          specie(std::move(specie)),
          tip(std::move(tip)),
          pret(pret)
    {
    }

    ~Consult() = default;

    // getters

    /*
     * returneaza codul consultatiei
     */
    string getCod() const;
    /*
     * returneaza numele consultatiei
     */
    string getNume() const;
    /*
     * returneaza specia consultatiei
     */
    string getSpecie() const;
    /*
     * returneaza tipul consultatiei
     */
    string getTip() const;
    /*
     * returneaza pretul consultatiei
     */
    double getPret() const;

};


#endif //SIMULARE_OOP_CONSULT_H

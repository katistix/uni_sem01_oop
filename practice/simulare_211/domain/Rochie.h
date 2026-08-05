//
// Created by Paul Tal on 13/05/2026.
//

#ifndef SIMULARE_211_ROCHIE_H
#define SIMULARE_211_ROCHIE_H
#include <string>

using std::string;


class Rochie
{
    int id;

    string denumire;
    int marime;
    double pret;
    bool disponibila;

public:
    Rochie(int id, string denumire, int marime, double pret, bool disponibila): id{id}, denumire{denumire}, marime{marime}, pret{pret}, disponibila{disponibila}{};
    ~Rochie() = default;

    // Getters
    int getId() const;
    string getDenumire() const;
    int getMarime() const;
    double getPret() const;
    bool getDisponibila() const;

    // setters
    void setRented();


};


#endif //SIMULARE_211_ROCHIE_H

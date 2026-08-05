//
// Created by Paul Tal on 18/05/2026.
//

#include "Masina.h"

string Masina::getNumber() const
{
    return this->nr;
}

string Masina::getMarca() const
{
    return this->marca;
}

int Masina::getAn() const
{
    return this->an;
}

double Masina::getPret() const
{
    return this->pret;
}

bool Masina::isInchiriata() const
{
    return this->inchiriata;
}

void Masina::setInchiriata(const bool val)
{
    this->inchiriata = val;
}

//
// Created by Paul Tal on 13/05/2026.
//

#include "Rochie.h"

int Rochie::getId() const
{
    return this->id;
}

string Rochie::getDenumire() const
{
    return this->denumire;
}

int Rochie::getMarime() const
{
    return this->marime;
}

double Rochie::getPret() const
{
    return this->pret;
}

bool Rochie::getDisponibila() const
{
    return this->disponibila;
}

void Rochie::setRented()
{
    this->disponibila = false;
}

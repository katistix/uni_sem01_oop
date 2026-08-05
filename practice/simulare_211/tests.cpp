//
// Created by Paul Tal on 13/05/2026.
//
#include <assert.h>
#include <iostream>
#include <string>

#include "domain/Rochie.h"

using namespace std;


// domain
void test_domain_rochie_constructor()
{
    const int id = 0;
    std::string denumire = "rochie1";
    const int marime = 1;
    const double pret = 1.2;
    const bool disponibila = true;
    const Rochie rochie = Rochie(id, denumire, marime, pret, disponibila);

    assert(rochie.getId() == id);
    assert(rochie.getDenumire() == denumire);
    assert(rochie.getMarime() == marime);
    assert(rochie.getPret() == pret);
    assert(rochie.getDisponibila() == disponibila);

}

void test_domain_rent()
{
    Rochie rochie = Rochie(0, "nume", 1, 1.2, true);
    assert(rochie.getDisponibila() == true);

    rochie.setRented();

    assert(rochie.getDisponibila() == false);
}

int main()
{
    cout << "Running tests...\n";

    test_domain_rochie_constructor();
    test_domain_rent();

    cout<<"All tests passed!\n";
}

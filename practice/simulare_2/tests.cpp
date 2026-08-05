//
// Created by Paul Tal on 18/05/2026.
//


#include <assert.h>
#include <iostream>

#include "domain/Masina.h"


using namespace std;


void test_domain()
{
    Masina m("numar", "marca",2000,100.2,false);

    assert(m.getNumber() == "numar");
    assert(m.getMarca() == "marca");
    assert(m.getAn() == 2000);
    assert(m.getPret() == 100.2);
    assert(m.isInchiriata() == false);

    // test setter
    m.setInchiriata(true);
    assert(m.isInchiriata() == true);
}

int main()
{
    cout << "running tests...\n";

    test_domain();

    cout << "all tests passed!\n";
}
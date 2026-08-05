//
// Created by Paul Tal on 26/06/2026.
//

#ifndef EXAMEN_PRACTIC_TESTE_H
#define EXAMEN_PRACTIC_TESTE_H


class Teste
{
    // le facem statice pt ca nu avem nevoie de instante

    static void teste_domain();
    static void teste_repo();
    static void teste_service();

public:
    static void run_tests();
};


#endif //EXAMEN_PRACTIC_TESTE_H

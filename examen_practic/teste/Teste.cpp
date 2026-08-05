//
// Created by Paul Tal on 26/06/2026.
//

#include "Teste.h"

#include <assert.h>
#include <filesystem>
#include <iostream>

#include "../domain/Utilaj.h"
#include "../repo/RepoUtilaje.h"
#include "../service/ServiceUtilaje.h"

void Teste::teste_domain()
{
    // creaza un obiect
    Utilaj* utilaj = new Utilaj(1,"nume", "123", 1);

    // teste getters
    assert(utilaj->get_id() == 1);
    assert(utilaj->get_denumire() == "nume");
    assert(utilaj->get_tip() == "123");
    assert(utilaj->get_cilindri() == 1);

    // teste setters
    utilaj->set_denumire("noua");
    assert(utilaj->get_denumire() == "noua");
    utilaj->set_tip("tipnou");
    assert(utilaj->get_tip() == "tipnou");
    utilaj->set_cilindri(4);
    assert(utilaj->get_cilindri() == 4);
}

void Teste::teste_repo()
{
    // copiaza datele de test
    string seedFile = "utilaje_seed.csv";
    string testFile = "utilaje_test.csv";
    std::filesystem::copy_file(seedFile,testFile, std::filesystem::copy_options::overwrite_existing);
    RepoUtilaje repo{testFile};

    /* seed:
    1,utilaj1,AA,4
    2,utilaj2,BB,2
    3,utilaj3,CC,2
    */

    // teste getAll
    std::vector<Utilaj*> utilaje = repo.getAll();
    assert(utilaje[0]->get_id()==1);
    assert(utilaje[0]->get_denumire()=="utilaj1");
    assert(utilaje[0]->get_tip()=="AA");
    assert(utilaje[0]->get_cilindri()==4);

    assert(utilaje[1]->get_id()==2);
    assert(utilaje[1]->get_denumire()=="utilaj2");
    assert(utilaje[1]->get_tip()=="BB");
    assert(utilaje[1]->get_cilindri()==2);

    assert(utilaje[2]->get_id()==3);
    assert(utilaje[2]->get_denumire()=="utilaj3");
    assert(utilaje[2]->get_tip()=="CC");
    assert(utilaje[2]->get_cilindri()==2);

    // teste deleteById()
    int sizeBefore = utilaje.size();
    repo.deleteById(1);
    utilaje = repo.getAll();
    assert(sizeBefore-1 == utilaje.size());

    // teste updateById
    repo.updateById(2,"updated","updated_tip", 8);
    utilaje = repo.getAll();
    assert(utilaje[0]->get_denumire() == "updated");
    assert(utilaje[0]->get_tip() == "updated_tip");
    assert(utilaje[0]->get_cilindri() == 8);
}

void Teste::teste_service()
{
    // copiaza datele de test
    string seedFile = "utilaje_seed.csv";
    string testFile = "utilaje_test.csv";
    std::filesystem::copy_file(seedFile,testFile, std::filesystem::copy_options::overwrite_existing);
    RepoUtilaje repo{testFile};
    /* seed:
    1,utilaj1,AA,4
    2,utilaj2,BB,2
    3,utilaj3,CC,2
    */

    // facem un service nou
    ServiceUtilaje service(&repo);

    // teste getAll()
    std::vector<Utilaj*> utilaje = service.getAll();
    assert(utilaje[0]->get_id()==1);
    assert(utilaje[0]->get_denumire()=="utilaj1");
    assert(utilaje[0]->get_tip()=="AA");
    assert(utilaje[0]->get_cilindri()==4);

    assert(utilaje[1]->get_id()==2);
    assert(utilaje[1]->get_denumire()=="utilaj2");
    assert(utilaje[1]->get_tip()=="BB");
    assert(utilaje[1]->get_cilindri()==2);

    assert(utilaje[2]->get_id()==3);
    assert(utilaje[2]->get_denumire()=="utilaj3");
    assert(utilaje[2]->get_tip()=="CC");
    assert(utilaje[2]->get_cilindri()==2);


    // teste deleteById()
    // ne asteptam la o eroare, ca e ultimul din acest tip
    try
    {
        service.deleteById(1);
        assert(false);
    }catch (const std::exception& ex)
    {
        assert(true);
    }

    // teste updateById
    service.updateById(2,"updated","updated_tip", 8);
    utilaje = service.getAll();
    assert(utilaje[1]->get_denumire() == "updated");
    assert(utilaje[1]->get_tip() == "updated_tip");
    assert(utilaje[1]->get_cilindri() == 8);

}

void Teste::run_tests()
{
    std::cout<<"rulam testele...\n";
    // rulam toate testele
    teste_domain();
    teste_repo();
    teste_service();
    std::cout<<"au trecut toate!\n";
}

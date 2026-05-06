#include <cassert>
#include <fstream>
#include <iostream>
#include <sstream>

#include "domain/Produs.h"
#include "utils/CustomVector.h"
#include "utils/ProdusComparators.h"
#include "repo/RepoProduse.h"
#include "repo/RepoProduseFile.h"
#include "validators/ProdusValidator.h"
#include "service/ServiceProduse.h"
#include "ui/UI.h"
#include "exceptions/RepositoryException.h"

using namespace std;

// ===== CustomVector =====

void test_custom_vector_constructor()
{
    const CustomVector<int> v;
    assert(v.get_size() == 0);
}

void test_custom_vector_add()
{
    CustomVector<int> v;
    v.add(42);
    assert(v.get_size() == 1);
    assert(v.get_by_index(0) == 42);
}

void test_custom_vector_resize()
{
    // capacity starts at 1, adding 3 elements forces resize
    CustomVector<int> v;
    v.add(1);
    v.add(2);
    v.add(3);
    assert(v.get_size() == 3);
    assert(v.get_by_index(0) == 1);
    assert(v.get_by_index(1) == 2);
    assert(v.get_by_index(2) == 3);
}

void test_custom_vector_remove()
{
    CustomVector<int> v;
    v.add(10);
    v.add(20);
    v.add(30);
    v.remove_index(1); // remove middle
    assert(v.get_size() == 2);
    assert(v.get_by_index(0) == 10);
    assert(v.get_by_index(1) == 30);
}

// ===== Produs =====

void test_produs_constructor()
{
    const Produs p(1, "nume1", "tip1", 3.14, "prod1");
    assert(p.getId() == 1);
    assert(strcmp(p.getNume(), "nume1") == 0);
    assert(strcmp(p.getTip(), "tip1") == 0);
    assert(p.getPret() == 3.14);
    assert(strcmp(p.getProducator(), "prod1") == 0);
}

void test_produs_default_constructor()
{
    const Produs p;
    assert(p.getId() == 0);
    assert(p.getPret() == 0.0);
}

void test_produs_copy_constructor()
{
    const Produs a(2, "abc", "tip", 5.0, "brand");
    const Produs b(a);
    assert(b.getId() == 2);
    assert(strcmp(b.getNume(), "abc") == 0);
    assert(strcmp(b.getTip(), "tip") == 0);
    assert(b.getPret() == 5.0);
    assert(strcmp(b.getProducator(), "brand") == 0);
    assert(b.getNume() != a.getNume()); // deep copy: different pointers
}

void test_produs_copy_assignment()
{
    const Produs a(3, "x", "y", 1.0, "z");
    Produs b(1, "old", "old", 0.0, "old");
    b = a;
    assert(b.getId() == 3);
    assert(strcmp(b.getNume(), "x") == 0);
    assert(b.getNume() != a.getNume()); // deep copy
}

void test_produs_self_assignment()
{
    Produs a(4, "self", "tip", 2.0, "brand");
    a = a; // must not crash or corrupt
    assert(a.getId() == 4);
    assert(strcmp(a.getNume(), "self") == 0);
}

void test_produs_stream_operator()
{
    const Produs p(1, "abc", "tip", 9.99, "brand");
    ostringstream oss;
    oss << p;
    const string result = oss.str();
    assert(result.find("abc") != string::npos);
    assert(result.find("brand") != string::npos);
}

// ===== ProdusComparators =====

void test_cmp_by_pret()
{
    const Produs cheap(1, "a", "t", 1.0, "p");
    const Produs expensive(2, "b", "t", 10.0, "p");
    assert(cmpByPret(cheap, expensive) == true);
    assert(cmpByPret(expensive, cheap) == false);
}

void test_cmp_by_id()
{
    const Produs low(1, "a", "t", 1.0, "p");
    const Produs high(5, "b", "t", 1.0, "p");
    assert(cmpById(low, high) == true);
    assert(cmpById(high, low) == false);
}

void test_cmp_by_name()
{
    const Produs apple(1, "apple", "t", 1.0, "p");
    const Produs banana(2, "banana", "t", 1.0, "p");
    assert(cmpByName(apple, banana) == true);
    assert(cmpByName(banana, apple) == false);
}

// ===== ValidationException =====

void test_validation_exception_single_message()
{
    const ValidationException ex("some error");
    assert(ex.getMessage() == "some error");
}

void test_validation_exception_multiple_messages()
{
    const ValidationException ex(vector<string>{"err1", "err2"});
    assert(ex.getMessage().find("err1") != string::npos);
    assert(ex.getMessage().find("err2") != string::npos);
}

// ===== ProdusValidator =====

void test_validator_valid()
{
    const Produs p(1, "name", "type", 5.0, "brand");
    ProdusValidator::validate(p); // must not throw
}

void test_validator_invalid_id()
{
    const Produs p(0, "name", "type", 5.0, "brand");
    try {
        ProdusValidator::validate(p);
        assert(false);
    } catch (const ValidationException& e) {
        assert(!e.getMessage().empty());
    }
}

void test_validator_negative_price()
{
    const Produs p(1, "name", "type", -1.0, "brand");
    try {
        ProdusValidator::validate(p);
        assert(false);
    } catch (const ValidationException& e) {
        assert(!e.getMessage().empty());
    }
}

void test_validator_empty_name()
{
    const Produs p(1, "", "type", 5.0, "brand");
    try {
        ProdusValidator::validate(p);
        assert(false);
    } catch (const ValidationException& e) {
        assert(!e.getMessage().empty());
    }
}

void test_validator_empty_type()
{
    const Produs p(1, "name", "", 5.0, "brand");
    try {
        ProdusValidator::validate(p);
        assert(false);
    } catch (const ValidationException& e) {
        assert(!e.getMessage().empty());
    }
}

void test_validator_empty_manufacturer()
{
    const Produs p(1, "name", "type", 5.0, "");
    try {
        ProdusValidator::validate(p);
        assert(false);
    } catch (const ValidationException& e) {
        assert(!e.getMessage().empty());
    }
}

void test_validator_multiple_errors()
{
    // id invalid AND price invalid — both errors in one throw
    const Produs p(-1, "name", "type", -5.0, "brand");
    try {
        ProdusValidator::validate(p);
        assert(false);
    } catch (const ValidationException& e) {
        assert(e.getMessage().find("ID") != string::npos);
    }
}

// ===== RepoProduse =====

void test_repo_add_and_get_all()
{
    RepoProduse repo;
    repo.add(Produs(1, "name", "type", 5.0, "brand"));
    assert(repo.getAll().size() == 1);
    assert(repo.getAll()[0].getId() == 1);
}

void test_repo_add_duplicate_throws()
{
    RepoProduse repo;
    repo.add(Produs(1, "name", "type", 5.0, "brand"));
    try {
        repo.add(Produs(1, "other", "type", 5.0, "brand"));
        assert(false);
    } catch (const RepositoryException& e) {
        assert(!e.message.empty());
    }
}

void test_repo_sterge()
{
    RepoProduse repo;
    repo.add(Produs(1, "name", "type", 5.0, "brand"));
    repo.sterge(1);
    assert(repo.getAll().size() == 0);
}

void test_repo_sterge_not_found_throws()
{
    try {
        RepoProduse repo;
        repo.sterge(99);
        assert(false);
    } catch (const RepositoryException& e) {
        assert(!e.message.empty());
    }
}

void test_repo_update()
{
    RepoProduse repo;
    repo.add(Produs(1, "old", "type", 5.0, "brand"));
    repo.update(Produs(1, "new", "type", 9.0, "brand"));
    assert(strcmp(repo.getAll()[0].getNume(), "new") == 0);
    assert(repo.getAll()[0].getPret() == 9.0);
}

void test_repo_update_not_found_throws()
{
    try {
        RepoProduse repo;
        repo.update(Produs(99, "name", "type", 1.0, "brand"));
        assert(false);
    } catch (const RepositoryException& e) {
        assert(!e.message.empty());
    }
}

// ===== CosCumparaturi =====

void test_cos_empty_state()
{
    const CosCumparaturi cos;
    assert(cos.getAll().empty());
    assert(cos.getPretTotal() == 0);
}

void test_cos_adauga_and_get_all()
{
    CosCumparaturi cos;
    const Produs produs(1, "lapte", "alimente", 7.5, "Napolact");

    cos.adauga(produs);

    const auto& produse = cos.getAll();
    assert(produse.size() == 1);
    assert(produse[0].getId() == 1);
    assert(strcmp(produse[0].getNume(), "lapte") == 0);
}

void test_cos_pret_total_multiple_products()
{
    CosCumparaturi cos;
    const Produs produs1(1, "lapte", "alimente", 7.5, "Napolact");
    const Produs produs2(2, "paine", "alimente", 4.25, "Vel Pitar");

    cos.adauga(produs1);
    cos.adauga(produs2);

    assert(cos.getPretTotal() == 11.75);
}

void test_cos_golire()
{
    CosCumparaturi cos;
    const Produs produs(1, "lapte", "alimente", 7.5, "Napolact");

    cos.adauga(produs);
    cos.golire();

    assert(cos.getAll().empty());
    assert(cos.getPretTotal() == 0);
}


// ===== ServiceProduse =====

void test_service_add()
{
    RepoProduse repo;
    CosCumparaturi cos;
    ProdusValidator val;
    const ServiceProduse srv(repo, cos, val);
    srv.add(1, "name", "type", 5.0, "brand");
    assert(srv.getAllProduse().size() == 1);
}

void test_service_add_invalid_throws()
{
    RepoProduse repo;
    CosCumparaturi cos;
    ProdusValidator val;
    const ServiceProduse srv(repo, cos, val);
    try {
        srv.add(0, "name", "type", 5.0, "brand"); // id=0 is invalid
        assert(false);
    } catch (const ValidationException& e) {
        assert(!e.getMessage().empty());
    }
}

void test_service_add_duplicate_throws()
{
    RepoProduse repo;
    CosCumparaturi cos;
    ProdusValidator val;
    const ServiceProduse srv(repo, cos, val);
    srv.add(1, "name", "type", 5.0, "brand");
    try {
        srv.add(1, "other", "type", 5.0, "brand");
        assert(false);
    } catch (const RepositoryException& e) {
        assert(!e.message.empty());
    }
}

void test_service_sterge()
{
    RepoProduse repo;
    CosCumparaturi cos;
    ProdusValidator val;
    const ServiceProduse srv(repo, cos, val);
    srv.add(1, "name", "type", 5.0, "brand");
    srv.sterge(1);
    assert(srv.getAllProduse().size() == 0);
}

void test_service_sterge_not_found_throws()
{
    RepoProduse repo;
    CosCumparaturi cos;
    ProdusValidator val;
    const ServiceProduse srv(repo, cos, val);
    try {
        srv.sterge(99);
        assert(false);
    } catch (const RepositoryException& e) {
        assert(!e.message.empty());
    }
}

void test_service_update()
{
    RepoProduse repo;
    CosCumparaturi cos;
    ProdusValidator val;
    const ServiceProduse srv(repo, cos, val);
    srv.add(1, "old", "type", 5.0, "brand");
    constexpr char name[] = "new";
    constexpr char tip[]  = "type";
    constexpr char prod[] = "brand";
    srv.update(1, name, tip, 9.0, prod);
    assert(strcmp(srv.getAllProduse()[0].getNume(), "new") == 0);
}

void test_service_update_invalid_throws()
{
    RepoProduse repo;
    CosCumparaturi cos;
    ProdusValidator val;
    const ServiceProduse srv(repo, cos, val);
    constexpr char name[] = "x";
    constexpr char tip[]  = "t";
    constexpr char prod[] = "p";
    try {
        srv.update(-1, name, tip, 1.0, prod); // id=-1 fails validation
        assert(false);
    } catch (const ValidationException& e) {
        assert(!e.getMessage().empty());
    }
}

void test_service_update_not_found_throws()
{
    RepoProduse repo;
    CosCumparaturi cos;
    ProdusValidator val;
    const ServiceProduse srv(repo, cos, val);
    constexpr char name[] = "x";
    constexpr char tip[]  = "t";
    constexpr char prod[] = "p";
    try {
        srv.update(10, name, tip, 1.0, prod);
        assert(false);
    } catch (const RepositoryException& e) {
        assert(!e.message.empty());
    }
}

void test_service_get_sorted_by_price()
{
    // getSorted swaps when cmp(j, j+1) is true (i.e. j < j+1) -> result is DESCENDING
    RepoProduse repo;
    CosCumparaturi cos;
    ProdusValidator val;
    const ServiceProduse srv(repo, cos, val);
    srv.add(1, "a", "t", 10.0, "p");
    srv.add(2, "b", "t", 30.0, "p");
    srv.add(3, "c", "t", 20.0, "p");

    const auto sorted = srv.getSorted(cmpByPret);
    assert(sorted.size() == 3);
    assert(sorted[0].getPret() >= sorted[1].getPret());
    assert(sorted[1].getPret() >= sorted[2].getPret());
}

void test_service_get_sorted_by_id()
{
    RepoProduse repo;
    CosCumparaturi cos;
    ProdusValidator val;
    const ServiceProduse srv(repo, cos, val);
    srv.add(3, "c", "t", 1.0, "p");
    srv.add(1, "a", "t", 1.0, "p");
    srv.add(2, "b", "t", 1.0, "p");

    const auto sorted = srv.getSorted(cmpById);
    // descending: 3, 2, 1
    assert(sorted[0].getId() == 3);
    assert(sorted[1].getId() == 2);
    assert(sorted[2].getId() == 1);
}

void test_service_get_sorted_by_name()
{
    RepoProduse repo;
    CosCumparaturi cos;
    ProdusValidator val;
    const ServiceProduse srv(repo, cos, val);
    srv.add(1, "banana", "t", 1.0, "p");
    srv.add(2, "apple",  "t", 1.0, "p");
    srv.add(3, "cherry", "t", 1.0, "p");

    const auto sorted = srv.getSorted(cmpByName);
    // descending alphabetical: cherry, banana, apple
    assert(strcmp(sorted[0].getNume(), "cherry") == 0);
    assert(strcmp(sorted[1].getNume(), "banana") == 0);
    assert(strcmp(sorted[2].getNume(), "apple")  == 0);
}

void test_service_get_filtered_matches()
{
    RepoProduse repo;
    CosCumparaturi cos;
    ProdusValidator val;
    const ServiceProduse srv(repo, cos, val);
    srv.add(1, "a", "electronics", 100.0, "p");
    srv.add(2, "b", "food",        5.0,   "p");
    srv.add(3, "c", "electronics", 200.0, "p");

    const auto result = srv.getFiltered([](const Produs& p){
        return strcmp(p.getTip(), "electronics") == 0;
    });
    assert(result.size() == 2);
}

void test_service_get_filtered_empty()
{
    RepoProduse repo;
    CosCumparaturi cos;
    ProdusValidator val;
    const ServiceProduse srv(repo, cos, val);
    srv.add(1, "a", "food", 5.0, "p");

    const auto result = srv.getFiltered([](const Produs& p){
        return strcmp(p.getTip(), "electronics") == 0;
    });
    assert(result.size() == 0);
}

void test_service_get_numar_produse_per_producator_empty()
{
    RepoProduse repo;
    CosCumparaturi cos;
    ProdusValidator val;
    const ServiceProduse srv(repo, cos, val);

    const auto statistica = srv.getNumarProdusePerProducator();
    assert(statistica.empty());
}

void test_service_get_numar_produse_per_producator_groups_correctly()
{
    RepoProduse repo;
    CosCumparaturi cos;
    ProdusValidator val;
    const ServiceProduse srv(repo, cos, val);

    srv.add(1, "laptop", "electronics", 3000.0, "Dell");
    srv.add(2, "monitor", "electronics", 1200.0, "Dell");
    srv.add(3, "telefon", "electronics", 2500.0, "Samsung");

    const auto statistica = srv.getNumarProdusePerProducator();
    assert(statistica.size() == 2);
    assert(statistica.at("Dell") == 2);
    assert(statistica.at("Samsung") == 1);
}

void test_ui_statistica_producatori_empty()
{
    RepoProduse repo;
    CosCumparaturi cos;
    ProdusValidator val;
    ServiceProduse srv(repo, cos, val);
    const UI ui(srv);

    istringstream input("7\n0\n");
    ostringstream output;

    auto* oldIn = cin.rdbuf(input.rdbuf());
    auto* oldOut = cout.rdbuf(output.rdbuf());

    ui.run();

    cin.rdbuf(oldIn);
    cout.rdbuf(oldOut);

    const string result = output.str();
    assert(result.find("Nu exista produse inregistrate.") != string::npos);
}

void test_ui_statistica_producatori_non_empty()
{
    RepoProduse repo;
    CosCumparaturi cos;
    ProdusValidator val;
    ServiceProduse srv(repo, cos, val);
    const UI ui(srv);

    srv.add(1, "laptop", "electronics", 3000.0, "Dell");
    srv.add(2, "monitor", "electronics", 1200.0, "Dell");
    srv.add(3, "telefon", "electronics", 2500.0, "Samsung");

    istringstream input("7\n0\n");
    ostringstream output;

    auto* oldIn = cin.rdbuf(input.rdbuf());
    auto* oldOut = cout.rdbuf(output.rdbuf());

    ui.run();

    cin.rdbuf(oldIn);
    cout.rdbuf(oldOut);

    const string result = output.str();
    assert(result.find("Dell -> 2 produse") != string::npos);
    assert(result.find("Samsung -> 1 produse") != string::npos);
}

void test_service_cos_add_by_name()
{
    RepoProduse repo;
    CosCumparaturi cos;
    ProdusValidator val;
    const ServiceProduse srv(repo, cos, val);

    srv.add(1, "lapte", "alimente", 7.5, "Napolact");
    srv.cos_add_by_name("lapte");

    const auto& produseDinCos = srv.cos_get_all();
    assert(produseDinCos.size() == 1);
    assert(strcmp(produseDinCos[0].getNume(), "lapte") == 0);
    assert(srv.cos_total() == 7.5);
}

void test_service_cos_add_by_name_not_found_throws()
{
    RepoProduse repo;
    CosCumparaturi cos;
    ProdusValidator val;
    const ServiceProduse srv(repo, cos, val);

    try
    {
        srv.cos_add_by_name("inexistent");
        assert(false);
    }
    catch (const RepositoryException& e)
    {
        assert(e.message == "Nu exista produsul cu numele dat!");
    }
}

void test_service_cos_goleste()
{
    RepoProduse repo;
    CosCumparaturi cos;
    ProdusValidator val;
    const ServiceProduse srv(repo, cos, val);

    srv.add(1, "lapte", "alimente", 7.5, "Napolact");
    srv.cos_add_by_name("lapte");
    srv.cos_goleste();

    assert(srv.cos_get_all().empty());
    assert(srv.cos_total() == 0);
}

void test_service_cos_total_empty()
{
    RepoProduse repo;
    CosCumparaturi cos;
    ProdusValidator val;
    const ServiceProduse srv(repo, cos, val);

    assert(srv.cos_total() == 0);
}

void test_service_cos_get_all_empty()
{
    RepoProduse repo;
    CosCumparaturi cos;
    ProdusValidator val;
    const ServiceProduse srv(repo, cos, val);

    assert(srv.cos_get_all().empty());
}

void test_service_cos_generate_exact_count_from_repo()
{
    RepoProduse repo;
    CosCumparaturi cos;
    ProdusValidator val;
    const ServiceProduse srv(repo, cos, val);

    srv.add(1, "lapte", "alimente", 7.5, "Napolact");
    srv.add(2, "paine", "alimente", 4.25, "VelPitar");
    srv.add(3, "apa", "bauturi", 3.0, "Dorna");

    srv.cos_generate(3);

    const auto& produseDinCos = srv.cos_get_all();
    assert(produseDinCos.size() == 3);

    for (const auto& produs : produseDinCos)
    {
        const bool existsInRepo = std::ranges::any_of(repo.getAll(), [&](const Produs& repoProdus)
        {
            return repoProdus.getId() == produs.getId();
        });
        assert(existsInRepo);
    }
}

void test_service_cos_generate_clears_previous_cart()
{
    RepoProduse repo;
    CosCumparaturi cos;
    ProdusValidator val;
    const ServiceProduse srv(repo, cos, val);

    srv.add(1, "lapte", "alimente", 7.5, "Napolact");
    srv.add(2, "paine", "alimente", 4.25, "VelPitar");

    srv.cos_add_by_name("lapte");
    assert(srv.cos_get_all().size() == 1);

    srv.cos_generate(2);

    assert(srv.cos_get_all().size() == 2);
}

void test_service_cos_generate_zero_results_in_empty_cart()
{
    RepoProduse repo;
    CosCumparaturi cos;
    ProdusValidator val;
    const ServiceProduse srv(repo, cos, val);

    srv.add(1, "lapte", "alimente", 7.5, "Napolact");
    srv.cos_add_by_name("lapte");

    srv.cos_generate(0);

    assert(srv.cos_get_all().empty());
    assert(srv.cos_total() == 0);
}

void test_service_cos_generate_negative_throws()
{
    RepoProduse repo;
    CosCumparaturi cos;
    ProdusValidator val;
    const ServiceProduse srv(repo, cos, val);

    try
    {
        srv.cos_generate(-1);
        assert(false);
    }
    catch (const RepositoryException& e)
    {
        assert(e.message == "Numarul de produse trebuie sa fie pozitiv!");
    }
}

void test_service_cos_generate_empty_repo_throws()
{
    RepoProduse repo;
    CosCumparaturi cos;
    ProdusValidator val;
    const ServiceProduse srv(repo, cos, val);

    try
    {
        srv.cos_generate(1);
        assert(false);
    }
    catch (const RepositoryException& e)
    {
        assert(e.message == "Nu se poate genera cosul dintr-un repo gol!");
    }
}

void test_service_cos_export_csv_empty_repo()
{
    RepoProduse repo;
    CosCumparaturi cos;
    ProdusValidator val;
    const ServiceProduse srv(repo, cos, val);

    srv.cos_export_csv("dummy.csv");
}

void test_service_cos_export_csv_non_empty_repo()
{
    RepoProduse repo;
    CosCumparaturi cos;
    ProdusValidator val;
    const ServiceProduse srv(repo, cos, val);

    srv.add(1, "lapte", "alimente", 7.5, "Napolact");
    srv.add(2, "paine", "alimente", 4.25, "VelPitar");

    srv.cos_export_csv("dummy.csv");
}

void test_repo_file()
{
    // test load/save
    {
        RepoProduseFile repo("test_produse.txt");
        // clear file
        std::ofstream out("test_produse.txt", std::ios::trunc);
        out.close();
        
        repo.add(Produs(1, "lapte", "alimente", 7.5, "Napolact"));
        assert(repo.getAll().size() == 1);
    }
    
    {
        // reload from file
        RepoProduseFile repo("test_produse.txt");
        assert(repo.getAll().size() == 1);
        assert(repo.getAll()[0].getId() == 1);
        assert(strcmp(repo.getAll()[0].getNume(), "lapte") == 0);
        
        repo.sterge(1);
        assert(repo.getAll().size() == 0);
    }
    
    {
        // reload again - should be empty
        RepoProduseFile repo("test_produse.txt");
        assert(repo.getAll().size() == 0);
    }
    remove("test_produse.txt");
}

int main()
{
    cout << "running tests...\n";

    test_custom_vector_constructor();
    test_custom_vector_add();
    test_custom_vector_resize();
    test_custom_vector_remove();

    test_produs_constructor();
    test_produs_default_constructor();
    test_produs_copy_constructor();
    test_produs_copy_assignment();
    test_produs_self_assignment();
    test_produs_stream_operator();

    test_cmp_by_pret();
    test_cmp_by_id();
    test_cmp_by_name();

    test_validation_exception_single_message();
    test_validation_exception_multiple_messages();

    test_validator_valid();
    test_validator_invalid_id();
    test_validator_negative_price();
    test_validator_empty_name();
    test_validator_empty_type();
    test_validator_empty_manufacturer();
    test_validator_multiple_errors();

    test_repo_add_and_get_all();
    test_repo_add_duplicate_throws();
    test_repo_sterge();
    test_repo_sterge_not_found_throws();
    test_repo_update();
    test_repo_update_not_found_throws();
    test_repo_file();

    test_cos_empty_state();
    test_cos_adauga_and_get_all();
    test_cos_pret_total_multiple_products();
    test_cos_golire();

    test_service_add();
    test_service_add_invalid_throws();
    test_service_add_duplicate_throws();
    test_service_sterge();
    test_service_sterge_not_found_throws();
    test_service_update();
    test_service_update_invalid_throws();
    test_service_update_not_found_throws();
    test_service_get_sorted_by_price();
    test_service_get_sorted_by_id();
    test_service_get_sorted_by_name();
    test_service_get_filtered_matches();
    test_service_get_filtered_empty();
    test_service_get_numar_produse_per_producator_empty();
    test_service_get_numar_produse_per_producator_groups_correctly();
    test_ui_statistica_producatori_empty();
    test_ui_statistica_producatori_non_empty();
    test_service_cos_add_by_name();
    test_service_cos_add_by_name_not_found_throws();
    test_service_cos_goleste();
    test_service_cos_total_empty();
    test_service_cos_get_all_empty();
    test_service_cos_generate_exact_count_from_repo();
    test_service_cos_generate_clears_previous_cart();
    test_service_cos_generate_zero_results_in_empty_cart();
    test_service_cos_generate_negative_throws();
    test_service_cos_generate_empty_repo_throws();
    test_service_cos_export_csv_empty_repo();
    test_service_cos_export_csv_non_empty_repo();

    cout << "all tests passed!\n";
    return 0;
}

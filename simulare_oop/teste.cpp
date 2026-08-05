//
// Created by Paul Tal on 20/05/2026.
//


#include <assert.h>
#include <iostream>
#include <fstream>
#include <filesystem>

#include "domain/Consult.h"
#include "repo/ConRepo.h"
#include "service/ConService.h"

using namespace std;

void test_domain()
{
    Consult c("A", "B", "C", "D", 100);

    assert(c.getCod() == "A");
    assert(c.getNume() == "B");
    assert(c.getSpecie() == "C");
    assert(c.getTip() == "D");
    assert(c.getPret() == 100);
}

void test_repo()
{
    const string testFile = "test_repo_temp.txt";

    {
        ofstream out(testFile);
        out << "1,Azorel,caine,control,100\n";
        out << "2,Tom,pisica,vaccin,200\n";
        out << "3,Max,caine,analize,300\n";
    }

    ConRepo repo(testFile);
    const auto& all = repo.getAll();

    assert(all.size() == 3);

    assert(all[0].getCod() == "1");
    assert(all[0].getNume() == "Azorel");
    assert(all[0].getSpecie() == "caine");
    assert(all[0].getTip() == "control");
    assert(all[0].getPret() == 100);

    assert(all[1].getCod() == "2");
    assert(all[1].getNume() == "Tom");
    assert(all[1].getSpecie() == "pisica");
    assert(all[1].getTip() == "vaccin");
    assert(all[1].getPret() == 200);

    assert(all[2].getCod() == "3");
    assert(all[2].getNume() == "Max");
    assert(all[2].getSpecie() == "caine");
    assert(all[2].getTip() == "analize");
    assert(all[2].getPret() == 300);

    filesystem::remove(testFile);
}

void test_repo_empty_lines()
{
    const string testFile = "test_repo_empty_lines.txt";

    {
        ofstream out(testFile);
        out << "\n";
        out << "1,Azorel,caine,control,100\n";
        out << "\n";
        out << "2,Tom,pisica,vaccin,200\n";
        out << "\n";
    }

    ConRepo repo(testFile);
    const auto& all = repo.getAll();

    assert(all.size() == 2);
    assert(all[0].getCod() == "1");
    assert(all[1].getCod() == "2");

    filesystem::remove(testFile);
}

void test_repo_missing_file()
{
    const string testFile = "fisier_care_nu_exista_12345.txt";

    filesystem::remove(testFile);

    ConRepo repo(testFile);
    const auto& all = repo.getAll();

    assert(all.empty());
}

void test_service()
{
    const string testFile = "test_service_temp.txt";

    {
        ofstream out(testFile);
        out << "1,Azorel,Caine,control,100\n";
        out << "2,Tom,Pisica,vaccin,200\n";
        out << "3,Max,caine,analize,300\n";
    }

    ConRepo repo(testFile);
    ConService service(repo);

    const auto& all = service.getAll();
    assert(all.size() == 3);

    auto result1 = service.getSearchResult("cai");
    assert(result1.size() == 2);
    assert(result1[0].getCod() == "1");
    assert(result1[1].getCod() == "3");

    auto result2 = service.getSearchResult("PIS");
    assert(result2.size() == 1);
    assert(result2[0].getCod() == "2");

    auto result3 = service.getSearchResult("");
    assert(result3.size() == 3);

    auto result4 = service.getSearchResult("hamster");
    assert(result4.empty());

    assert(service.getResult("1", 3) == 300);
    assert(service.getResult("2", 2) == 400);
    assert(service.getResult("999", 5) == -1);

    filesystem::remove(testFile);
}

int main()
{
    cout << "starting tests...\n";
    test_domain();
    test_repo();
    test_repo_empty_lines();
    test_repo_missing_file();
    test_service();
    cout << "all passsed!\n";
}
//
// Created by Paul Tal on 24/06/2026.
//

#ifndef STUDENTI_TESTS_H
#define STUDENTI_TESTS_H
#include <cassert>
#include <filesystem>
#include <__filesystem/filesystem_error.h>

#include "../domain/Student.h"
#include "../repo/StudentiRepo.h"

class Tests
{
private:
    static void teste_domain()
    {
        Student s{1,"paul", 20, "info"};

        // testare getters
        assert(s.getId() == 1);
        assert(s.getNume() == "paul");
        assert(s.getVarsta() == 20);
        assert(s.getFacultate() == "info");
    }

    static void teste_repo()
    {
        // copiaza datele de test
        string seedFile = "studenti_seed.csv";
        string testFile = "studenti_test.csv";
        filesystem::copy_file(seedFile,testFile, filesystem::copy_options::overwrite_existing);
        StudentiRepo repo{testFile};

        assert(repo.getAll().size() == 10);

    }



public:
    static void testAll()
    {
        teste_domain();
        teste_repo();
    }
};


#endif //STUDENTI_TESTS_H

//
// Created by Paul Tal on 24/06/2026.
//

#include "StudentiService.h"


vector<Student> StudentiService::getAllStudents() const
{
    return repo_.getAll();
}

void StudentiService::imbatraneste()
{
    undoList.push_back(repo_.getAll());
    redoList.clear();
    repo_.imbatraneste();
}

void StudentiService::intinereste()
{
    undoList.push_back(repo_.getAll());
    redoList.clear();
    repo_.intinereste();
}

void StudentiService::stergeStudentById(const int id)
{
    undoList.push_back(repo_.getAll());
    redoList.clear();
    repo_.stergeStudentById(id);
}


void StudentiService::undo()
{
    // daca avem la ce sa dam undo
    if (!undoList.empty())
    {
        // salveaza starea curenta in redoList pentru a putea reveni la ea
        redoList.push_back(repo_.getAll());

        // incarca in repo datele din last snapshot
        repo_.salveaza(undoList.back());

        // sterge ultimul undo
        undoList.pop_back();
    }
}

void StudentiService::redo()
{
    // daca avem la ce sa dam redo
    if (!redoList.empty())
    {
        // salveaza starea curenta in undo pentru a putea da undo din nou
        undoList.push_back(repo_.getAll());

        // incarca in repo ultimul redo
        repo_.salveaza(redoList.back());

        // stergea starea folosita
        redoList.pop_back();
    }
}

#ifndef LAB07_UNDO_H
#define LAB07_UNDO_H

#include "../domain/Produs.h"
#include "../repo/RepoAbstract.h"

class ActiuneUndo {
public:
    virtual void doUndo() = 0;
    virtual ~ActiuneUndo() = default;
};

class UndoAdauga : public ActiuneUndo {
private:
    int idProdusAdaugat;
    RepoAbstract& repo;
public:
    UndoAdauga(const int id, RepoAbstract& r) : idProdusAdaugat(id), repo(r) {}
    void doUndo() override {
        repo.sterge(idProdusAdaugat);
    }
};

class UndoSterge : public ActiuneUndo {
private:
    Produs produsSters;
    RepoAbstract& repo;
public:
    UndoSterge(const Produs& p, RepoAbstract& r) : produsSters(p), repo(r) {}
    void doUndo() override {
        repo.add(produsSters);
    }
};

class UndoModifica : public ActiuneUndo {
private:
    Produs produsVechi;
    RepoAbstract& repo;
public:
    UndoModifica(const Produs& p, RepoAbstract& r) : produsVechi(p), repo(r) {}
    void doUndo() override {
        repo.update(produsVechi);
    }
};

#endif //LAB07_UNDO_H

#ifndef LAB07_UNDO_H
#define LAB07_UNDO_H

#include "../domain/Produs.h"
#include "../repo/RepoProduse.h"

class ActiuneUndo {
public:
    virtual void doUndo() = 0;
    virtual ~ActiuneUndo() = default;
};

class UndoAdauga : public ActiuneUndo {
private:
    int idProdusAdaugat;
    RepoProduse& repo;
public:
    UndoAdauga(int id, RepoProduse& r) : idProdusAdaugat(id), repo(r) {}
    void doUndo() override {
        repo.sterge(idProdusAdaugat);
    }
};

class UndoSterge : public ActiuneUndo {
private:
    Produs produsSters;
    RepoProduse& repo;
public:
    UndoSterge(const Produs& p, RepoProduse& r) : produsSters(p), repo(r) {}
    void doUndo() override {
        repo.add(produsSters);
    }
};

class UndoModifica : public ActiuneUndo {
private:
    Produs produsVechi;
    RepoProduse& repo;
public:
    UndoModifica(const Produs& p, RepoProduse& r) : produsVechi(p), repo(r) {}
    void doUndo() override {
        repo.update(produsVechi);
    }
};

#endif //LAB07_UNDO_H

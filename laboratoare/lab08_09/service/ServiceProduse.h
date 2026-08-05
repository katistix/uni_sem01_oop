//
// Created by paultal on 02.04.2026.
//

#ifndef LAB07_SERVICEPRODUSE_H
#define LAB07_SERVICEPRODUSE_H

#include <map>
#include <string>
#include <memory>
#include <vector>
#include <functional>

#include "../repo/CosCumparaturi.h"
#include "../repo/RepoAbstract.h"
#include "../validators/ProdusValidator.h"
#include "Undo.h"
#include "../utils/Observer.h"

class ServiceProduse
{
private:
    RepoAbstract &repo;
    CosCumparaturi &cos;
    ProdusValidator &validator;
    mutable std::vector<std::unique_ptr<ActiuneUndo>> undoActions;

public:
    ServiceProduse(RepoAbstract &_repo, CosCumparaturi &_cos_cumparaturi, ProdusValidator &_val)
        : repo{_repo}, cos{_cos_cumparaturi}, validator{_val} {}

    void add(int id, const char *nume, const char *tip, double pret, const char *producator) const;
    void sterge(int id) const;
    void update(int id, const char* name, const char* tip, double pret, const char* producator) const;
    void undo() const;
    [[nodiscard]] const std::vector<Produs>& getAllProduse() const;

    std::vector<Produs> getSorted(const std::function<bool(const Produs&, const Produs&)>& cmp) const;
    std::vector<Produs> getFiltered(const std::function<bool(const Produs&)>& predicate) const;
    std::map<std::string, int> getNumarProdusePerProducator() const;

    // Cos
    void cos_goleste() const;
    void cos_add_by_name(const char *name) const;
    void cos_delete_by_name(const char *name) const;
    void cos_generate(int n) const;
    double cos_total() const;
    [[nodiscard]] const std::vector<Produs>& cos_get_all() const;
    void cos_export_csv(const std::string& filename) const;
    void cos_add_observer(Observer* obs) const;
    void cos_remove_observer(Observer* obs) const;


};


#endif //LAB07_SERVICEPRODUSE_H

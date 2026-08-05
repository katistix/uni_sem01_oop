//
// Created by paultal on 02.04.2026.
//

#include "ServiceProduse.h"
#include "../exceptions/RepositoryException.h"
#include <random>
#include <fstream>
#include <algorithm>
#include <cstring>

void ServiceProduse::add(const int id, const char* nume, const char* tip, const double pret, const char* producator) const
{
    const Produs p(id, nume, tip, pret, producator);

    ProdusValidator::validate(p);

    this->repo.add(p);
    undoActions.push_back(std::make_unique<UndoAdauga>(id, repo));
}

void ServiceProduse::sterge(const int id) const
{
    const auto& all = this->repo.getAll();
    const auto it = std::find_if(all.begin(), all.end(), [id](const Produs& p) {
        return p.getId() == id;
    });

    if (it == all.end()) {
        throw RepositoryException("Nu exista produsul cu id-ul dat!");
    }

    undoActions.push_back(std::make_unique<UndoSterge>(*it, repo));
    this->repo.sterge(id);
}

void ServiceProduse::update(const int id, const char* name, const char* tip, const double pret, const char* producator) const
{
    const Produs p(id, name, tip, pret, producator);
    ProdusValidator::validate(p);

    const auto& all = this->repo.getAll();
    const auto it = std::find_if(all.begin(), all.end(), [id](const Produs& p) {
        return p.getId() == id;
    });

    if (it == all.end()) {
        throw RepositoryException("Nu exista produsul cu id-ul dat!");
    }

    undoActions.push_back(std::make_unique<UndoModifica>(*it, repo));

    this->repo.update(p);
}

void ServiceProduse::undo() const {
    if (undoActions.empty()) {
        throw RepositoryException("Nu mai exista operatii pentru undo!");
    }
    undoActions.back()->doUndo();
    undoActions.pop_back();
}

const std::vector<Produs>& ServiceProduse::getAllProduse() const
{
    return this->repo.getAll();
}

std::vector<Produs> ServiceProduse::getSorted(const std::function<bool(const Produs&, const Produs&)>& cmp) const
{
    std::vector<Produs> result = this->repo.getAll();
    std::sort(result.begin(), result.end(), [cmp](const Produs& a, const Produs& b)
    {
        return cmp(b, a);
    });

    return result;
}

std::vector<Produs> ServiceProduse::getFiltered(const std::function<bool(const Produs&)>& predicate) const
{
    std::vector<Produs> result;
    const std::vector<Produs>& all = this->repo.getAll();

    std::copy_if(all.begin(), all.end(), std::back_inserter(result), predicate);

    return result;
}

std::map<std::string, int> ServiceProduse::getNumarProdusePerProducator() const
{
    std::map<std::string, int> statistica;

    for (const auto& produs : this->repo.getAll())
    {
        statistica[produs.getProducator()]++;
    }

    return statistica;
}

void ServiceProduse::cos_goleste() const
{
    this->cos.golire();
}

void ServiceProduse::cos_add_by_name(const char* name) const
{
    const auto it = std::find_if(this->repo.getAll().begin(), this->repo.getAll().end(), [name](const Produs& produs)
    {
        return std::strcmp(produs.getNume(), name) == 0;
    });

    if (it == this->repo.getAll().end())
    {
        throw RepositoryException("Nu exista produsul cu numele dat!");
    }

    this->cos.adauga(*it);
}

void ServiceProduse::cos_delete_by_name(const char* name) const
{
    this->cos.stergeDupaNume(name);
}

void ServiceProduse::cos_generate(const int n) const
{
    if (n < 0)
    {
        throw RepositoryException("Numarul de produse trebuie sa fie pozitiv!");
    }

    const auto& all = this->repo.getAll();
    if (all.empty() && n > 0)
    {
        throw RepositoryException("Nu se poate genera cosul dintr-un repo gol!");
    }

    this->cos.golire();
    if (n == 0)
    {
        return;
    }

    static std::mt19937 mt{std::random_device{}()};
    std::uniform_int_distribution<std::size_t> dist(0, all.size() - 1);

    for (int i = 0; i < n; i++)
    {
        this->cos.adauga(all[dist(mt)]);
    }
}

double ServiceProduse::cos_total() const
{
    return this->cos.getPretTotal();
}

const std::vector<Produs>& ServiceProduse::cos_get_all() const
{
    return this->cos.getAll();
}

void ServiceProduse::cos_export_csv(const std::string& filename) const
{
    std::ofstream out(filename);
    if (!out.is_open()) {
        throw RepositoryException("Nu s-a putut deschide fisierul pentru export CSV!");
    }

    for (const auto& p : this->cos.getAll()) {
        out << p.getId() << "," << p.getNume() << "," << p.getTip() << "," << p.getPret() << "," << p.getProducator() << "\n";
    }
    out.close();
}

void ServiceProduse::cos_add_observer(Observer* obs) const
{
    this->cos.addObserver(obs);
}

void ServiceProduse::cos_remove_observer(Observer* obs) const
{
    this->cos.removeObserver(obs);
}

#include "RepoProduseFile.h"
#include <fstream>
#include <sstream>

RepoProduseFile::RepoProduseFile(std::string filename) : RepoProduse(), filename(std::move(filename)) {
    loadFromFile();
}

void RepoProduseFile::loadFromFile() {
    std::ifstream in(filename);
    if (!in.is_open()) {
        return;
    }

    std::string line;
    while (std::getline(in, line)) {
        if (line.empty()) continue;
        std::stringstream ss(line);
        std::string idStr, nume, tip, pretStr, producator;

        std::getline(ss, idStr, ',');
        std::getline(ss, nume, ',');
        std::getline(ss, tip, ',');
        std::getline(ss, pretStr, ',');
        std::getline(ss, producator, ',');

        if (!idStr.empty() && !pretStr.empty()) {
            Produs p(std::stoi(idStr), nume.c_str(), tip.c_str(), std::stod(pretStr), producator.c_str());
            RepoProduse::add(p);
        }
    }
    in.close();
}

void RepoProduseFile::saveToFile() {
    std::ofstream out(filename);
    if (!out.is_open()) {
        return;
    }

    for (const auto& p : getAll()) {
        out << p.getId() << "," << p.getNume() << "," << p.getTip() << "," << p.getPret() << "," << p.getProducator() << "\n";
    }
    out.close();
}

void RepoProduseFile::add(const Produs& p) {
    RepoProduse::add(p);
    saveToFile();
}

void RepoProduseFile::sterge(int id) {
    RepoProduse::sterge(id);
    saveToFile();
}

void RepoProduseFile::update(const Produs& p) {
    RepoProduse::update(p);
    saveToFile();
}

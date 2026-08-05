//
// Created by Paul Tal on 24/06/2026.
//

#ifndef TRACTOARE_REPOTRACTOARE_H
#define TRACTOARE_REPOTRACTOARE_H
#include <fstream>
#include <iostream>
#include <sstream>
#include <utility>
#include <vector>

#include "../domain/Tractor.h"

using std::ifstream;
using std::ofstream;
using std::stringstream;

class RepoTractoare
{
private:
    std::vector<Tractor> tractors_;
    string filename;

    void saveToFile() const
    {
        ofstream fout(filename);
        if (!fout.is_open()) return;

        // scrie fiecare tractor in fisier
        for (const auto& t: tractors_)
        {
            fout << t.getId() << "," << t.getNume() << "," << t.getTip() << "," << t.getNrRoti() << "\n";
        }
        fout.close();
    }

    void loadFromFile()
    {
        ifstream fin(filename);
        if (!fin.is_open()) return;

        string line;
        while (getline(fin,line))
        {
            // skip empty lines
            if (line.empty()) continue;

            stringstream ss(line);
            // split in variabile
            string id_str, nume, tip, nrRoti_str;
            if (
                getline(ss,id_str,',') &&
                getline(ss, nume, ',') &&
                getline(ss, tip, ',') &&
                getline(ss, nrRoti_str, ',')
            )
            {
                Tractor t(std::stoi(id_str),nume,tip,std::stoi(nrRoti_str));
                tractors_.push_back(t);
            }
        }
        fin.close();
    }

    void printAll() const
    {
        for (const auto& t  : tractors_)
        {
            std::cout << t.getNume() << "\n";
        }
    }

public:
    explicit RepoTractoare(string  filename)
        : filename(std::move(filename))
    {
        loadFromFile();
        printAll();
    }

    std::vector<Tractor> getAll();
    void adaugaTractor(const Tractor& t);
    void scadeRoti(const int id);


};


#endif //TRACTOARE_REPOTRACTOARE_H

//
// Created by Paul Tal on 25/06/2026.
//

#ifndef MELODII2_REPOMELODII_H
#define MELODII2_REPOMELODII_H
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <utility>
#include <vector>
#include "../domain/Melodie.h"

using std::string;
using std::vector;

class RepoMelodii
{
private:
    vector<Melodie> melodii_;
    string filename;

    void loadFromFile()
    {
        std::ifstream fin(filename);
        if (!fin.is_open()) return;

        string line;
        while (getline(fin, line))
        {
            std::stringstream ss(line);

            string id_str, titlu, artist, gen;

            if (
            getline(ss, id_str, ',') &&
            getline(ss, titlu, ',') &&
            getline(ss, artist, ',') &&
            getline(ss, gen, ',')
            )
            {
                int id = std::stoi(id_str);

                // Creaza un obiect melodie
                Melodie melodie(id,titlu,artist,gen);
                melodii_.push_back(melodie);
            }
        }

        fin.close();
    }

    void storeToFile() const
    {
        std::ofstream fout(filename);
        if (!fout.is_open()) return;

        for (const auto& m : melodii_)
        {
            fout << m.get_id() << "," << m.get_titlu() << "," << m.get_artist() << "," << m.get_gen() << "\n";
        }

        fout.close();
    }

public:
    RepoMelodii(string  filename): filename(std::move(filename))
    {
        loadFromFile();

        // print all loaded
        for (const auto& m:  melodii_)
        {
            std::cout << m.get_titlu() << "\n";
        }
    };

    [[nodiscard]] vector<Melodie> getAll() const
    {
        return melodii_;
    }

    void add(const Melodie& m)
    {
        // verifica sa fie ID unic
        for (const auto& mel: melodii_)
        {
            if (m.get_id() == mel.get_id())
            {
                throw std::runtime_error("ID deja existent!");
            }
        }

        melodii_.push_back(m);

        storeToFile();
    }

    void deleteById(int id)
    {
        // verifica sa fie ID unic
        int index=-1;
        for (int i=0;i<melodii_.size();i++)
        {
            if (melodii_[i].get_id() == id)
            {
                index = i;
            }
        }

        if (index<0)
        {
            throw std::runtime_error("id negasit");
        }

        melodii_.erase(melodii_.begin() + index);

        storeToFile();
    }
};


#endif //MELODII2_REPOMELODII_H

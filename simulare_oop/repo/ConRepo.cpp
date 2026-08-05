//
// Created by Paul Tal on 20/05/2026.
//

#include "ConRepo.h"
#include <fstream>
#include <iostream>
#include <sstream>

using namespace std;

void ConRepo::load()
{

    // load from file
    ifstream in(filepath);
    if (!in.is_open())
    {
        cout << "failed to open file: "<< filepath <<endl;
        return;
    }

    string line;
    while (getline(in, line))
    {
        cout << line << "\n";
        // skip empty lines
        if (line.empty()) continue;

        // define fields
        stringstream ss(line);
        string codStr, numeStr, specieStr, tipStr, pretStr;
        // split
        getline(ss, codStr, ',');
        getline(ss, numeStr, ',');
        getline(ss, specieStr, ',');
        getline(ss, tipStr, ',');
        getline(ss, pretStr, ',');

        // creaza un obiect
        auto c = Consult(codStr, numeStr, specieStr, tipStr, stod(pretStr));

        // adauga in data
        this->data.push_back(c);
    }
}

void ConRepo::store() const
{

    ofstream out(filepath);
    if (!out.is_open())
    {
        cout << "failed to open: " << filepath << endl;
        return;
    }

    string line;

    for (const auto& c: this->getAll())
    {
        string cod = c.getCod();
        string nume = c.getNume();
        string specie = c.getSpecie();
        string tip = c.getTip();
        string pretStr = to_string(c.getPret());

        out << format("{},{},{},{},{}\n",
            c.getCod(),
            c.getNume(),
            c.getSpecie(),
            c.getTip(),
            c.getPret()
        );
    }


}

ConRepo::ConRepo(string filepath)
{
    /*
     * constructor repo, primeste fisierul de storage
     */
    this->filepath = filepath;
    load();
}

const vector<Consult>& ConRepo::getAll() const
{
    /*
     * retureaza o referinta la un vector cu toate consultatiile
     */
    return this->data;
}

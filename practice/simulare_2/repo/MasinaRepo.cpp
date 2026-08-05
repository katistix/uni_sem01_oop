//
// Created by Paul Tal on 18/05/2026.
//

#include "MasinaRepo.h"

#include <fstream>
#include <iostream>
#include <sstream>
#include <utility>

using namespace  std;

void MasinaRepo::loadFromFile()
{
    // open file
    ifstream in(filepath);

    if (!in.is_open())
    {
        cout << "failed to open: " << filepath << "\n";
        return;
    }

    cout << "ok\n";

    this->masini.clear();
    // read it line by line
    string line;
    while (getline(in, line))
    {
        // skip empty lines
        if (line.empty()) continue;

        // create a stream reader
        stringstream ss(line);
        // fields
        string numarStr, marcaStr,anStr,pretStr,inchiriataStr;
        // split
        getline(ss, numarStr, ',');
        getline(ss, marcaStr, ',');
        getline(ss, anStr, ',');
        getline(ss, pretStr, ',');
        getline(ss, inchiriataStr, ',');

        bool inchiriata = false;
        if (inchiriataStr == "True") inchiriata = true;

        auto m = Masina(numarStr,marcaStr, stoi(anStr), stod(pretStr), inchiriata);
        // cout <<numarStr<<endl;
        // add this to the data
        this->masini.push_back(m);
    }
}

void MasinaRepo::storeToFile() const
{
    ofstream out(filepath);

    if (!out.is_open())
    {
        cout << "failed to open: " << filepath << "\n";
        return;
    }

    for (const auto& m:masini)
    {
        out << format("{},{},{},{},{}\n",
            m.getNumber(),
            m.getMarca(),
            m.getAn(),
            m.getPret(),
            m.isInchiriata() ? "True" : "False"
        );
    }
}

MasinaRepo::MasinaRepo(string filepath)
{
    // this->filepath = std::move(filepath);
    this->filepath = filepath;

    // load from the file
    this->loadFromFile();
}

const vector<Masina>& MasinaRepo::getAll() const
{
    return this->masini;
}

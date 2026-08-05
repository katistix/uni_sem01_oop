//
// Created by Paul Tal on 13/05/2026.
//

#include "RochieRepo.h"
#include <fstream>
#include <sstream>
using namespace std;

void RochieRepo::load()
{
    // load data from the data file
    ifstream in(filepath);

    if (!in.is_open()) {
        cout << "can't open " << filepath << "\n";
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
        string idStr, denumire, marimeStr, pretStr, disponibilaStr;
        // split
        getline(ss, idStr, ',');
        getline(ss, denumire, ',');
        getline(ss, marimeStr, ',');
        getline(ss, pretStr, ',');
        getline(ss, disponibilaStr, ',');

        // create object
        bool disponibila;
        if (disponibilaStr == "True") disponibila = true;
        else disponibila = false;

        auto r = Rochie(stoi(idStr), denumire, stoi(marimeStr), stod(pretStr), disponibila);

        // add this to the data
        this->data.push_back(r);
    }
}

void RochieRepo::store()
{
    // store the data into the data file
    ofstream out(filepath);

    if (!out.is_open()) {
        cout << "can't open " << filepath << "\n";
        return;
    }


    string line;
    for (const auto& r: this->getAll())
    {
        string id = std::to_string(r.getId());
        string nume = r.getDenumire();
        string marime = std::to_string(r.getMarime());
        string pret = std::to_string(r.getPret());
        string disponibila = "False";
        if (r.getDisponibila()) disponibila = "True";

        line = id+","+nume+","+marime+","+pret+","+disponibila;

        out << line << "\n";
    }
}

RochieRepo::RochieRepo(string filepath)
{
    this->filepath = filepath;
    this->load();
}

const vector<Rochie>& RochieRepo::getAll() const
{
    return this->data;
}

bool RochieRepo::rent(int id)
{
    // gaseste rochia cu id-ul id si actualizeaza
    for (auto& r: this->data)
    {
        if (r.getId() == id && r.getDisponibila() == true)
        {
            r.setRented();
            store();
            return true;
        }
    }
    return false;
}

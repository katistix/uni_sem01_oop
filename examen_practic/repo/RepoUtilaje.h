//
// Created by Paul Tal on 26/06/2026.
//

#ifndef EXAMEN_PRACTIC_REPOUTILAJE_H
#define EXAMEN_PRACTIC_REPOUTILAJE_H
#include <fstream>
#include <sstream>
#include <string>

#include "../domain/Utilaj.h"


using std::ofstream;
using std::ifstream;
using std::stringstream;

class RepoUtilaje
{
private:
    std::string filename;
    std::vector<Utilaj*> utilaje_;

    /**
     * salveaza datele din repo in fisier
     */
    void saveToFile() const
    {
        ofstream fout(filename);
        if (!fout.is_open()) return;

        // scrie fiecare utilaj in fisier
        for (const auto& u: utilaje_)
        {
            fout << u->get_id() << "," << u->get_denumire() << "," << u->get_tip() << "," << u->get_cilindri() << "\n";
        }
        fout.close();
    }

    /**
     * incarca datele din fisier in repo
     */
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
            string id_str, denumire, tip, cilindri_str;
            if (
                getline(ss,id_str,',') &&
                getline(ss, denumire, ',') &&
                getline(ss, tip, ',') &&
                getline(ss, cilindri_str, ',')
            )
            {
                Utilaj* t = new Utilaj(std::stoi(id_str),denumire,tip,std::stoi(cilindri_str));
                utilaje_.push_back(t);
            }
        }
        fin.close();
    }
public:
    explicit RepoUtilaje(const std::string& filename)
        : filename(filename)
    {
        loadFromFile();
    }

    /**
     *
     * @return vector<Utilaj*> lista de utilaje din repo
     */
    [[nodiscard]] std::vector<Utilaj*> getAll() const;

    /**
     *
     * @param id id-ul dat
     * @return utilajul cu id-ul dat
     */
    [[nodiscard]] Utilaj* getById(int id) const;

    /**
     *
     * @param id id-ul utilajului pe care vrem sa il stergem
     * @exception daca nu a fost gasit se arunca un runtime_error
     */
    void deleteById(int id);

    /**
     *
     * @param id id-ul elementului pe care vrem sa-l modificam
     * @param denumire denumirea noua
     * @param tip tipul nou de utilaj
     * @param cilindri numarul nou de cilindrii
     */
    void updateById(int id, const string& denumire, const string& tip, int cilindri);
};


#endif //EXAMEN_PRACTIC_REPOUTILAJE_H

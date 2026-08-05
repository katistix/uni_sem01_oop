//
// Created by Paul Tal on 24/06/2026.
//

#ifndef STUDENTI_STUDENTIREPO_H
#define STUDENTI_STUDENTIREPO_H
#include <assert.h>
#include <fstream>
#include <sstream>
#include <vector>

#include "../domain/Student.h"

using namespace std;

class StudentiRepo
{
private:
    vector<Student> students_;
    string filename_;

    void loadFromFile()
    {
        ifstream fin(filename_);
        if (!fin.is_open()) return;

        // citeste linie cu linie
        string line;
        while (getline(fin, line))
        {
            // skip empty lines
            if (line.empty()) continue;

            stringstream ss(line);
            string id_str, nume, varsta_str, facultate;
            if (
            getline(ss,id_str,',') &&
            getline(ss,nume,',') &&
            getline(ss, varsta_str, ',') &&
            getline(ss, facultate, ',')
            )
            {
                int id = stoi(id_str);
                int varsta = stoi(varsta_str);
                Student s{id,nume,varsta,facultate};
                students_.push_back(s);
            }
        }
        fin.close();
    }

    void saveToFile()
    {
        ofstream fout(filename_);
        if (!fout.is_open()) return;

        // scriem fiecare student
        for (const auto& st:students_)
        {
            fout << st.getId() << "," << st.getNume() << "," << st.getVarsta() << "," << st.getFacultate() << "\n";
        }
        fout.close();
    }
public:
    // constructor
    StudentiRepo(string filename): filename_(move(filename))
    {
        // incarca datele din fisier
        loadFromFile();
    }

    vector<Student> getAll() const;
    void stergeStudentById(const int id);
    void imbatraneste();
    void intinereste();
    // metoda care salveaza o alta stare modificata a listei, primita de la service
    void salveaza(const vector<Student>& newStudents);
};


#endif //STUDENTI_STUDENTIREPO_H

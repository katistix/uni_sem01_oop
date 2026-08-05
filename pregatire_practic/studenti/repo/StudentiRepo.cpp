//
// Created by Paul Tal on 24/06/2026.
//

#include "StudentiRepo.h"

vector<Student> StudentiRepo::getAll() const
{
    return students_;
}

void StudentiRepo::stergeStudentById(const int id)
{
    vector<Student> newStudents;
    for (auto& st: students_)
    {
        if (st.getId()!=id)
        {
            newStudents.push_back(st);
        }
    }

    students_ = newStudents;
    saveToFile();
}

void StudentiRepo::imbatraneste()
{
    for (auto& st: students_)
    {
        st.imbatranire();
    }
    saveToFile();
}

void StudentiRepo::intinereste()
{
    for (auto& st: students_)
    {
        st.intinerire();
    }
    saveToFile();
}

void StudentiRepo::salveaza(const vector<Student>& newStudents)
{
    students_ = newStudents;
    saveToFile();
}

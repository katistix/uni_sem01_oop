//
// Created by Paul Tal on 24/06/2026.
//

#ifndef STUDENTI_STUDENT_H
#define STUDENTI_STUDENT_H
#include <string>


class Student
{
private:
    int id;
    std::string nume;
    int varsta;
    std::string facultate;

public:

    // constructor
    Student(const int id, std::string nume, const int varsta, std::string facultate): id{id},nume{std::move(nume)}, varsta(varsta), facultate(std::move(facultate)){};

    // getters
    [[nodiscard]] int getId() const
    {
        return id;
    }

    [[nodiscard]] const std::string& getNume() const
    {
        return nume;
    }

    [[nodiscard]] int getVarsta() const
    {
        return varsta;
    }

    [[nodiscard]] const std::string& getFacultate() const
    {
        return facultate;
    }

    // setters
    void intinerire()
    {
        varsta--;
    }
    void imbatranire()
    {
        varsta++;
    }

    void setVarsta(const int newVarsta)
    {
        varsta = newVarsta;
    }




};


#endif //STUDENTI_STUDENT_H
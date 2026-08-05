//
// Created by Paul Tal on 24/06/2026.
//

#ifndef STUDENTI_STUDENTISERVICE_H
#define STUDENTI_STUDENTISERVICE_H
#include "../repo/StudentiRepo.h"


class StudentiService
{
    StudentiRepo& repo_;

    vector<vector<Student>> undoList;
    vector<vector<Student>> redoList;


public:
    StudentiService(StudentiRepo& repo): repo_(repo) {};

    vector<Student> getAllStudents() const;
    void imbatraneste();
    void intinereste();
    void stergeStudentById(int id);

    void undo();
    void redo();

};


#endif //STUDENTI_STUDENTISERVICE_H

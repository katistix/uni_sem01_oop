//
// Created by Paul Tal on 24/06/2026.
//

#ifndef STUDENTI_STUDENTTABLEMODEL_H
#define STUDENTI_STUDENTTABLEMODEL_H

#include  <QAbstractTableModel>
#include <qbrush.h>

#include "../domain/Student.h"

class StudentsTableModel : public QAbstractTableModel
{
private:
    std::vector<Student> students_;

public:

    StudentsTableModel(QObject *parent = nullptr): QAbstractTableModel(parent){}

    // trebuie sa implementam cel putin 3 metode
    [[nodiscard]] int rowCount(const QModelIndex& parent) const override
    {
        return static_cast<int>(students_.size());
    }

    [[nodiscard]] int columnCount(const QModelIndex& parent) const override
    {
        return 4;
    }

    QVariant data(const QModelIndex& index, const int role) const override
    {
        // validam indexul
        if (!index.isValid() || index.row() > students_.size()) return {};

        // preluam studentul cerut
        const auto& s = students_[index.row()];

        // daca se cere partea de display
        if (role==Qt::DisplayRole)
        {
            // in functie de ce coloana se cere
            switch (index.column())
            {
            case 0: return s.getId();
            case 1: return s.getNume().data();
            case 2: return s.getVarsta();
            case 3: return s.getFacultate().data();
            default: return {};
            }
        }


        // daca se cere background-ul
        if (role==Qt::BackgroundRole)
        {
            // culori diferinte in functie de facultate
            if (s.getFacultate() == "info")
            {
                return QBrush(Qt::red);
            }
            if (s.getFacultate() == "mate")
            {
                return  QBrush(Qt::darkGreen);
            }
        }

        return {};
    }

    // pt header custom
    QVariant headerData(int section, Qt::Orientation orientation, int role) const override
    {
        // daca e display role si orizontal
        if (role==Qt::DisplayRole && orientation == Qt::Horizontal)
        {
            // in functie de coloana
            switch (section)
            {
            case 0: return "ID";
            case 1: return "Nume";
            case 2: return "Varsta";
            case 3: return "Facultate";
                default: return {};
            }
        }
        return {};
    }

    // metoda de a seta studentii
    void setStudenti(const std::vector<Student>& newStudents)
    {
        beginResetModel();
        students_ = newStudents;
        std::sort(students_.begin(), students_.end(), [](const Student& a, const Student& b)
        {
            return a.getVarsta() < b.getVarsta();
        });
        endResetModel();
    }
};

#endif //STUDENTI_STUDENTTABLEMODEL_H

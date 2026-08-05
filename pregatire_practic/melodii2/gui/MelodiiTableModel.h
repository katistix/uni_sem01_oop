//
// Created by Paul Tal on 25/06/2026.
//

#ifndef MELODII2_MELODIITABLEMODEL_H
#define MELODII2_MELODIITABLEMODEL_H

#include  <QAbstractTableModel>
#include <algorithm>

#include "../domain/Melodie.h"

class MelodiiTableModel : public QAbstractTableModel
{
private:
    std::vector<Melodie> melodies_;

public:
    void setMelodies(const std::vector<Melodie>& newMelodies)
    {
        beginResetModel();

        // sortare dupa autor
        melodies_ = newMelodies;
        std::ranges::sort(melodies_, [](const Melodie& a, const Melodie& b)
        {
            return a.get_artist() < b.get_artist();
        });

        endResetModel();
    }


    [[nodiscard]] int rowCount(const QModelIndex& parent) const override
    {
        return static_cast<int>(melodies_.size());
    }
    [[nodiscard]] int columnCount(const QModelIndex& parent) const override
    {
        return 4+2;
    }
    [[nodiscard]] QVariant data(const QModelIndex& index, int role) const override
    {
        // valideaza indexul
        if (!index.isValid() || index.row() > melodies_.size())
        {
            return {};
        }

        // melodia curenta
        const Melodie& m = melodies_[index.row()];

        int acelasiAutor =0;
        int acelasiGen = 0;

        for (const auto& mel: melodies_)
        {
            if (mel.get_artist() == m.get_artist()) acelasiAutor++;
            if (mel.get_gen() == m.get_gen()) acelasiGen++;
        }

        // daca vreau sa afisez textul
        if (role == Qt::DisplayRole)
        {
            switch (index.column())
            {
            case 0: return m.get_id();
            case 1: return QString::fromStdString(m.get_titlu());
            case 2: return QString::fromStdString(m.get_artist());
            case 3: return QString::fromStdString(m.get_gen());
            case 4: return acelasiAutor;
            case 5: return  acelasiGen;
            default: return {};
            }
        }

        // daca vreau sa afisez culoarea de bg
        if (role == Qt::BackgroundRole)
        {
            // TODO: coloreaza
            return {};
        }

        return {};
    }

    QVariant headerData(int section, Qt::Orientation orientation, int role) const override
    {
        if (role == Qt::DisplayRole && orientation == Qt::Horizontal)
        {
            switch (section)
            {
            case 0: return "ID";
            case 1: return "titlu";
            case 2: return "artist";
            case 3: return "gen";
            case 4: return "nr autor";
            case 5: return "nr gen";
                default: return {};
            }
        }

        return {};
    }


};

#endif //MELODII2_MELODIITABLEMODEL_H

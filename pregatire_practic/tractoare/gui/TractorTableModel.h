//
// Created by Paul Tal on 24/06/2026.
//

#ifndef TRACTOARE_TRACTORTABLEMODEL_H
#define TRACTOARE_TRACTORTABLEMODEL_H
#include  <QAbstractTableModel>
#include <vector>

#include "../domain/Tractor.h"

using std::vector;

class TractorTableModel : public QAbstractTableModel
{
private:
    vector<Tractor> tractoare_;
    string tipSelectat;
public:
    int rowCount(const QModelIndex& parent) const override
    {
        return static_cast<int>(tractoare_.size());
    }
    int columnCount(const QModelIndex& parent) const override
    {
        return 5;
    }

    QVariant data(const QModelIndex& index, int role) const override
    {
        // validam indexul
        if (!index.isValid() || index.row() > tractoare_.size()) return {};
        // preluam tractorul
        Tractor t = tractoare_[index.row()];
        // TODO: numara cate sunt de acelasi tip
        // daca cere display
        if (role==Qt::DisplayRole)
        {
            // returneaza in functie de coloana
            switch (index.column())
            {
            case 0: return t.getId();
            case 1: return t.getNume().data();
            case 2: return t.getTip().data();
            case 3: return  t.getNrRoti();
            case 4: return 0; // TODO: numarul de tractoare de acelasi tip
                default: return {};
            }
        }


        // daca cere bg
        if (role==Qt::BackgroundRole)
        {
            // decide ce culoare sa fie
            if (tipSelectat == t.getTip())
            {
                return QBrush(Qt::red);
            }
        }

        return {};

    }

    QVariant headerData(int section, Qt::Orientation orientation, int role) const override
    {
        if (role==Qt::DisplayRole && orientation==Qt::Horizontal)
        {
            switch (section)
            {
            case 0: return "ID";
            case 1: return  "NUME";
            case 2: return "TIP";
            case 3: return "NR ROTI";
            case 4: return "SIMILARE";
                default: return {};
            }
        }

        return {};
    }


    void setTractoare(const vector<Tractor>& tractoare)
    {
        beginResetModel();

        tractoare_ = tractoare;

        endResetModel();
    }

    void setTipSelectat(const string& tip)
    {
        // forteaza redesenare
        beginResetModel();
        tipSelectat=tip;
        endResetModel();
    }
};

#endif //TRACTOARE_TRACTORTABLEMODEL_H

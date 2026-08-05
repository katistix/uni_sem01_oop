//
// Created by Paul Tal on 26/06/2026.
//

#ifndef EXAMEN_PRACTIC_UTILAJTABLEMODEL_H
#define EXAMEN_PRACTIC_UTILAJTABLEMODEL_H

#include  <QAbstractTableModel>
#include <utility>

#include "../domain/Utilaj.h"

class UtilajTableModel : public QAbstractTableModel
{
private:
    std::vector<Utilaj*> utilaje;

public:
    /**
     *
     * @param newUtilaje noua lista de utilaje ce urmeaza sa fie afisata
     */
    void setUtilaje(const std::vector<Utilaj*>& newUtilaje)
    {
        beginResetModel();

        utilaje = newUtilaje;

        // sortam dupa tip si dupa denumire
        std::sort(utilaje.begin(), utilaje.end(), [](Utilaj* a, Utilaj* b)
        {
            if (a->get_tip() < b->get_tip())
            {
                return true;
            }
            if (a->get_tip() == b->get_tip())
            {
                return a->get_denumire() < b->get_denumire();
            }
            return false;
        });

        endResetModel();
    }

    /**
     *
     * @param parent
     * @return numarul de linii din tabel
     */
    [[nodiscard]] int rowCount(const QModelIndex& parent) const override
    {
        return static_cast<int>(utilaje.size());
    }

    [[nodiscard]] int columnCount(const QModelIndex& parent) const override
    {
        return 5;
    }

    /**
     *
     * @param index
     * @param role
     * @return QVariant care spune ce contine tabelul
     */
    QVariant data(const QModelIndex& index, int role) const override
    {
        // valideaza index
        if (!index.isValid() || index.row() > utilaje.size())
        {
            return {};
        }

        // elementul
        Utilaj* u = utilaje[index.row()];

        // numaram cate sunt de acelasi tip
        int acelasiTip = 0;
        for (const Utilaj* utl:utilaje)
        {
            if (utl->get_tip() == u->get_tip())
            {
                acelasiTip++;
            }
        }


        // daca e display role
        if (role == Qt::DisplayRole)
        {
            switch (index.column())
            {
            case 0: return u->get_id();
            case 1: return QString::fromStdString(u->get_denumire());
            case 2: return QString::fromStdString(u->get_tip());
            case 3: return u->get_cilindri();
            case 4: return acelasiTip;
                default:return{};
            }
        }

        return {};
    }

    // header custom
    QVariant headerData(int section, Qt::Orientation orientation, int role) const override
    {
        // daca e display role si orizontal
        if (role==Qt::DisplayRole && orientation == Qt::Horizontal)
        {
            // in functie de coloana
            switch (section)
            {
            case 0: return "ID";
            case 1: return "nume";
            case 2: return "tip";
            case 3: return "cilindri";
            case 4: return "nr similare";
            default: return {};
            }
        }
        return {};
    }
};


#endif //EXAMEN_PRACTIC_UTILAJTABLEMODEL_H

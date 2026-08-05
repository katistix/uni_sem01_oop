//
// Created by Paul Tal on 24/06/2026.
//

#ifndef TRACTOARE_GUI_H
#define TRACTOARE_GUI_H
#include <qwidget.h>

#include "TractorTableModel.h"
#include <QTableView>
#include  <QHBoxLayout>
#include <QPushButton>
#include  <QLineEdit>
#include  <QMessageBox>
#include  <QComboBox>

#include "DesenRotiWidget.h"
#include "../service/ServiceTractoare.h"

class GUI : public QWidget
{
private:
    int idTractorSelectat=-1;
    ServiceTractoare* srv_;

    TractorTableModel* model_;
    QTableView* table;

    QPushButton* dummyBtn;


    // add form
    QLineEdit* idInput;
    QLineEdit* numeInput;
    QLineEdit* tipInput;
    QLineEdit* numarRotiInput;
    QPushButton* addBtn;

    // combo
    QComboBox* combo;

    // desen roti
    DesenRotiWidget* desen;



    void initGUI()
    {
        auto* windowLayout = new QHBoxLayout(this);
        table = new QTableView;
        table->setSelectionBehavior(QTableView::SelectRows);
        table->setModel(model_);
        dummyBtn = new QPushButton("dummy");

        // add form
        idInput = new QLineEdit;
        idInput->setPlaceholderText("ID");
        numeInput = new QLineEdit;
        numeInput->setPlaceholderText("Denumire");
        tipInput = new QLineEdit;
        tipInput->setPlaceholderText("Tip");
        numarRotiInput = new QLineEdit;
        numarRotiInput->setPlaceholderText("Nr. Roti");
        addBtn = new QPushButton("Add");



        QVBoxLayout* rightLayout = new QVBoxLayout;
        rightLayout->addWidget(idInput);
        rightLayout->addWidget(numeInput);
        rightLayout->addWidget(tipInput);
        rightLayout->addWidget(numarRotiInput);
        rightLayout->addWidget(addBtn);

        // combobox
        combo = new QComboBox;
        combo->setPlaceholderText("<niciun tip selectat>");


        // desen
        desen = new DesenRotiWidget;
        desen->setFixedHeight(40);

        QVBoxLayout* table_drawing_layout = new QVBoxLayout;
        table_drawing_layout->addWidget(table);
        table_drawing_layout->addWidget(desen);
        windowLayout->addLayout(table_drawing_layout);
        windowLayout->addLayout(rightLayout);
        windowLayout->addWidget(combo);
    }

    void incarcaCombobox()
    {
        combo->blockSignals(true);
        combo->clear();

        std::set<string> tipuri;
        // generam setul de tipuri unice
        for (const auto& t: srv_->getAllTractoare())
        {
            tipuri.insert(t.getTip());
        }

        // adaugam tipurile in combobox
        for (const auto& tip : tipuri)
        {
            combo->addItem(QString::fromStdString(tip));
        }

        combo->blockSignals(false);

        // reseteaza tipul selectat
        model_->setTipSelectat(combo->currentText().toStdString());

    }


    void connectSignals()
    {
        connect(addBtn, &QPushButton::clicked, this, [this]()
        {
            try
            {
                int id = idInput->text().toInt();
                string nume = numeInput->text().toStdString();
                string tip = tipInput->text().toStdString();
                int nrRoti = numarRotiInput->text().toInt();

                // validare inputuri
                if (nume=="") throw std::runtime_error("nume nu poate sa fie vid");
                if (tip=="") throw std::runtime_error("tip nu poate sa fie vid");
                if (!(nrRoti%2==0 && nrRoti>=2 && nrRoti<=16)) throw std::runtime_error("numarRoti sa fie numar par intre 2 si 16");

                srv_->adaugaTractor(id, nume,tip, nrRoti);


            }catch (const std::exception& ex)
            {
                QMessageBox::warning(this, "Eroare validare", QString::fromStdString(ex.what()));
                return;
            }

            // QMessageBox::warning(this, "Ok", QString::fromStdString("Tractor adaugat cu succes!"));

            // update ui
            model_->setTractoare(srv_->getAllTractoare());
            incarcaCombobox();
        });

        connect(combo, &QComboBox::currentTextChanged, this, [this]()
        {
            model_->setTipSelectat(combo->currentText().toStdString());
        });

        // selectie tractor
        connect(table->selectionModel(), &QItemSelectionModel::selectionChanged, this, [this]()
        {
            // daca nu e nimic, deseneaza 0 roti
            if (table->selectionModel()->selectedIndexes().isEmpty())
            {
                idTractorSelectat=-1;
                desen->setNrRoti(0);
                return;
            }

            // luam randul selectat
            int row = table->selectionModel()->selectedIndexes().at(0).row();
            idTractorSelectat = table->model()->index(row,0).data().toInt();
            int nrRotiSelectate = table->model()->index(row, 3).data().toInt();

            desen->setNrRoti(nrRotiSelectate);


        });

        // actualizam callback-ul sa scada din rotile tractorului selectat
        desen->onClickRoata = [this]()
        {
            std::cout << "pressed: " << idTractorSelectat << "\n";
            srv_->scadeRoti(idTractorSelectat);
            const vector<Tractor> trs = srv_->getAllTractoare();
            model_->setTractoare(trs);
            int numar_nou = 0;
            for (int i=0;i<trs.size();i++)
            {
                if (trs[i].getId() == idTractorSelectat)
                {
                    numar_nou = trs[i].getNrRoti();
                }
            }
            desen->setNrRoti(numar_nou);
        };
    }
public:
    GUI(ServiceTractoare* srv) : srv_(srv)
    {
        model_ = new TractorTableModel;

        initGUI();
        connectSignals();

        // refresh table
        model_->setTractoare(srv_->getAllTractoare());
        incarcaCombobox();
    }
};

#endif //TRACTOARE_GUI_H

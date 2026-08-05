//
// Created by Paul Tal on 25/06/2026.
//

#ifndef MELODII2_GUI_H
#define MELODII2_GUI_H
#include "MelodiiTableModel.h"
#include "../service/ServiceMelodii.h"

#include  <QTableView>
#include <QVBoxLayout>
#include  <QMessageBox>
#include <QLineEdit>
#include  <QHBoxLayout>
#include <QPushButton>

class GUI : public QWidget
{
private:
    ServiceMelodii* service_;

    MelodiiTableModel* model;
    QTableView* table;

    QLineEdit* titluInput;
    QLineEdit* artistInput;
    QLineEdit* genInput;
    QPushButton* adaugaBtn;

    QPushButton* deleteBtn;

    void initGUI()
    {

        table = new QTableView;

        table->setModel(model);
        table->setSelectionBehavior(QAbstractItemView::SelectRows);
        table->setSelectionMode(QAbstractItemView::SingleSelection);

        // layout
        auto* windowLayout = new QHBoxLayout(this);




        windowLayout->addWidget(table);

        // right panel
        // add form
        titluInput = new QLineEdit;
        titluInput->setPlaceholderText("titlu");
        artistInput = new QLineEdit;
        artistInput->setPlaceholderText("artist");
        genInput = new QLineEdit;
        genInput->setPlaceholderText("gen");
        adaugaBtn = new QPushButton("Adauga melodie!");

        auto* rightLayout = new QVBoxLayout;
        rightLayout->addWidget(titluInput);
        rightLayout->addWidget(artistInput);
        rightLayout->addWidget(genInput);
        rightLayout->addWidget(adaugaBtn);

        windowLayout->addLayout(rightLayout);

        // delete button
        deleteBtn = new QPushButton("Delete!");
        windowLayout->addWidget(deleteBtn);

    }

    void connectSignals()
    {

        // adaugare
        connect(adaugaBtn, &QPushButton::clicked, this, [this]()
        {
            // preia datele
            const string titlu = titluInput->text().toStdString();
            const string artist = artistInput->text().toStdString();
            const string gen = genInput->text().toStdString();

            // VALIDEAZA INPUT
            if (titlu.empty())
            {
                QMessageBox::warning(this, "Titlu invalid!", "titlul nu trebuie sa fie gol");
                return;
            }

            if (artist.empty())
            {
                QMessageBox::warning(this, "Artist invalid!", "trebuie artist");
                return;
            }

            if (gen!="pop" && gen!="rock" && gen!="folk" && gen!="disco")
            {
                QMessageBox::warning(this, "Gen invalid!", "genul este invalid");
                return;
            }

            try
            {
                service_->creazaMelodie(titlu,artist,gen);
            }catch (const std::exception& ex)
            {
                QMessageBox::warning(this, "Eroare", ex.what());
                return;
            }

            titluInput->clear();
            artistInput->clear();
            genInput->clear();

            // update ui
            model->setMelodies(service_->getAll());
        });

        connect(deleteBtn, &QPushButton::clicked, this, [this]()
        {
            if (!table->selectionModel()->hasSelection())
            {
                return;
            }
            // get the selected item's id
            int id = table->selectionModel()->selectedRows(0).first().data().toInt();

            try
            {
                service_->deleteById(id);
            }catch (const std::exception& ex)
            {
                QMessageBox::warning(this, "Eroare", ex.what());
                return;
            }

            // update ui
            model->setMelodies(service_->getAll());
        });

    }

public:
    GUI(ServiceMelodii* srv) : service_(srv)
    {
        // initialize the model
        model = new MelodiiTableModel;

        initGUI();
        connectSignals();

        // load the data into the view
        model->setMelodies(service_->getAll());
    };
};


#endif //MELODII2_GUI_H

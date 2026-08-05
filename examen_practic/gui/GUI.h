//
// Created by Paul Tal on 26/06/2026.
//

#ifndef EXAMEN_PRACTIC_GUI_H
#define EXAMEN_PRACTIC_GUI_H
#include <iostream>
#include <QWidget>
#include <QTableView>
#include  <QPushButton>

#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QMessageBox>
#include <QLineEdit>
#include <QRadioButton>
#include <QButtonGroup>

#include "UtilajTableModel.h"
#include "DesenWidget.h"
#include "../service/ServiceUtilaje.h"


class GUI : public QWidget
{
private:
    int idUtilajSelectat = -1;
    ServiceUtilaje* service;


    UtilajTableModel* model;

    QTableView* table;
    DesenWidget* desenWidget;

    // delete
    QPushButton* deleteBtn;


    // update form
    QLineEdit* denumireEdit;
    QLineEdit* tipEdit;
    QRadioButton* radio1;
    QRadioButton* radio2;
    QRadioButton* radio4;
    QRadioButton* radio8;
    QButtonGroup* cilindriGroup;
    QPushButton* confirmEditBtn;


    void updateDesen()
    {
        std::array<int, 4> frecvente {0, 0, 0, 0};

        for (const auto* utilaj: service->getAll())
        {
            const int cilindri = utilaj->get_cilindri();
            if (cilindri == 1) frecvente[0]++;
            if (cilindri == 2) frecvente[1]++;
            if (cilindri == 4) frecvente[2]++;
            if (cilindri == 8) frecvente[3]++;
        }

        desenWidget->setCilindrii(frecvente);
    }

    void initGUI()
    {

        QHBoxLayout* windowLayout = new QHBoxLayout(this);

        QVBoxLayout* leftLayout = new QVBoxLayout();
        table = new QTableView;
        table->setModel(model);
        table->setSelectionBehavior(QAbstractItemView::SelectRows);
        table->setSelectionMode(QAbstractItemView::SingleSelection);
        leftLayout->addWidget(table);

        desenWidget = new DesenWidget;
        desenWidget->setMinimumHeight(160);
        leftLayout->addWidget(desenWidget);

        windowLayout->addLayout(leftLayout);

        deleteBtn = new QPushButton("delete");
        windowLayout->addWidget(deleteBtn);

        // form layout
        QVBoxLayout* formLayout = new QVBoxLayout();
        denumireEdit = new QLineEdit;
        denumireEdit->setPlaceholderText("denumire");
        tipEdit = new QLineEdit;
        tipEdit->setPlaceholderText("tip");

        radio1 = new QRadioButton("1");
        radio2 = new QRadioButton("2");
        radio4 = new QRadioButton("4");
        radio8 = new QRadioButton("8");
        cilindriGroup = new QButtonGroup(this);
        cilindriGroup->addButton(radio1, 1);
        cilindriGroup->addButton(radio2, 2);
        cilindriGroup->addButton(radio4, 4);
        cilindriGroup->addButton(radio8, 8);

        confirmEditBtn = new QPushButton("update");

        formLayout->addWidget(denumireEdit);
        formLayout->addWidget(tipEdit);
        formLayout->addWidget(radio1);
        formLayout->addWidget(radio2);
        formLayout->addWidget(radio4);
        formLayout->addWidget(radio8);
        formLayout->addWidget(confirmEditBtn);

        windowLayout->addLayout(formLayout);

    }

    void connectSignals()
    {

        connect(deleteBtn, &QPushButton::clicked, this, [this]()
        {
            if (!table->selectionModel()->hasSelection())
            {
                return;
            }


            // preia id-ul elementului selectat
            int id = table->selectionModel()->selectedRows(0).first().data().toInt();

            try
            {
                service->deleteById(id);
            }catch (const std::exception& ex)
            {
                QMessageBox::warning(this, "Eroare", ex.what());
                return;
            }

            // update ui
            model->setUtilaje(service->getAll());
            updateDesen();
        });

        connect(confirmEditBtn, &QPushButton::clicked, this, [this]()
        {
            if (!table->selectionModel()->hasSelection())
            {
                return;
            }


            // preia id-ul elementului selectat
            int id = table->selectionModel()->selectedRows(0).first().data().toInt();

            try
            {
                // incearca sa faci ceva...
                string denumireNoua = denumireEdit->text().toStdString();
                string tipNou = tipEdit->text().toStdString();
                int cilindriNoi = cilindriGroup->checkedId();

                service->updateById(id, denumireNoua, tipNou, cilindriNoi);

                denumireEdit->clear();
                tipEdit->clear();
                cilindriGroup->setExclusive(false);
                radio1->setChecked(false);
                radio2->setChecked(false);
                radio4->setChecked(false);
                radio8->setChecked(false);
                cilindriGroup->setExclusive(true);
            }catch (const std::exception& ex)
            {
                QMessageBox::warning(this, "Eroare", ex.what());
                return;
            }

            // update ui
            model->setUtilaje(service->getAll());
            updateDesen();
        });

        // selectie utilaj pt a popula textediturile
        connect(table->selectionModel(), &QItemSelectionModel::selectionChanged, this, [this]()
        {
            // daca nu e nimic, deseneaza 0 roti
            if (table->selectionModel()->selectedIndexes().isEmpty())
            {
                idUtilajSelectat=-1;
                denumireEdit->clear();
                tipEdit->clear();
                cilindriGroup->setExclusive(false);
                radio1->setChecked(false);
                radio2->setChecked(false);
                radio4->setChecked(false);
                radio8->setChecked(false);
                cilindriGroup->setExclusive(true);
                return;
            }

            // luam randul selectat
            int row = table->selectionModel()->selectedIndexes().at(0).row();
            idUtilajSelectat = table->model()->index(row,0).data().toInt();
            string denumireSelectat = table->model()->index(row, 1).data().toString().toStdString();
            denumireEdit->setText(QString::fromStdString(denumireSelectat));
            string tipSelectat = table->model()->index(row, 2).data().toString().toStdString();
            tipEdit->setText(QString::fromStdString(tipSelectat));
            int cilindriSelectati = table->model()->index(row, 3).data().toInt();
            if (cilindriSelectati == 1) radio1->setChecked(true);
            if (cilindriSelectati == 2) radio2->setChecked(true);
            if (cilindriSelectati == 4) radio4->setChecked(true);
            if (cilindriSelectati == 8) radio8->setChecked(true);
        });


    }

public:
    GUI(ServiceUtilaje* service_utilaje) : service(service_utilaje)
    {
        // initializam modelul
        model = new UtilajTableModel;

        initGUI();
        connectSignals();

        // load data
        model->setUtilaje(service->getAll());
        updateDesen();

    }
};


#endif //EXAMEN_PRACTIC_GUI_H

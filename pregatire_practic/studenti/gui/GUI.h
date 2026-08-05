//
// Created by Paul Tal on 24/06/2026.
//

#ifndef STUDENTI_GUI_H
#define STUDENTI_GUI_H

#include <QTableView>

#include "StudentsTableModel.h"
#include <QHBoxLayout>

#include "../service/StudentiService.h"
#include <QMessageBox>


class GUI : public QWidget
{
    StudentiService& srv_;


    StudentsTableModel* model;

    // componente
    QTableView* table{};

    // butoane
    QPushButton* intinerireBtn;
    QPushButton* imbatranireBtn;
    QPushButton* stergeBtn;

    QPushButton* undoButton;
    QPushButton* redoButton;

    void initGUI()
    {
        auto* windowLayout = new QHBoxLayout(this);

        table = new QTableView;
        table->setModel(model);
        table->setSelectionBehavior(QAbstractItemView::SelectRows);
        table->setSelectionMode(QAbstractItemView::MultiSelection);

        intinerireBtn = new QPushButton("Intinerire");
        imbatranireBtn = new QPushButton("Imbatranire");
        stergeBtn = new QPushButton("Sterge");
        undoButton = new QPushButton("Undo");
        redoButton = new QPushButton("Redo");

        windowLayout->addWidget(table);
        windowLayout->addWidget(intinerireBtn);
        windowLayout->addWidget(imbatranireBtn);
        windowLayout->addWidget(stergeBtn);
        windowLayout->addWidget(undoButton);
        windowLayout->addWidget(redoButton);
    }

    void connectSignals()
    {
        connect(imbatranireBtn,&QPushButton::clicked, this, [this]()
        {
            srv_.imbatraneste();
            model->setStudenti(srv_.getAllStudents());
        });

        connect(intinerireBtn, &QPushButton::clicked, this, [this]()
        {
            srv_.intinereste();
            model->setStudenti(srv_.getAllStudents());
        });

        // pt stergere
        connect(stergeBtn, &QPushButton::clicked, this, [this]()
        {
            // get the IDs of the students to delete
            QModelIndexList list = table->selectionModel()->selectedIndexes();

            if (list.isEmpty())
            {
                QMessageBox::warning(this, "Atentie", "Nu ai selectat niciun student!");
                return;
            }
            for (auto index:list)
            {
                // get the id...
                const int id = index.data(Qt::DisplayRole).toInt();
                srv_.stergeStudentById(id);
            }

            model->setStudenti(srv_.getAllStudents());
        });

        // undo redo
        connect(undoButton, &QPushButton::clicked, this, [this]()
        {
            srv_.undo();
            model->setStudenti(srv_.getAllStudents()); // update ui
        });
        connect(redoButton, &QPushButton::clicked, this, [this]()
        {
            srv_.redo();
            model->setStudenti(srv_.getAllStudents()); // update ui
        });
    }

public:

    GUI(StudentiService& srv): srv_(srv)
    {
        // creaza model
        model = new StudentsTableModel(this);

        initGUI();
        connectSignals();

        // incarca modelul
        model->setStudenti(srv_.getAllStudents());
    }
};


#endif //STUDENTI_GUI_H

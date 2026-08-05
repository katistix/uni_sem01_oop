//
// Created by Paul Tal on 13/05/2026.
//

#include "GUI.h"


#include  <QHBoxLayout>
#include <QPushButton>
#include  <QMessageBox>

GUI::GUI(Service& srv) : srv{srv} {
    initGUI();
    connectSignals();
    reloadList(srv.getAll());
}

void GUI::initGUI()
{
    this->setWindowTitle("Simulare 211 - Rochii");

    QHBoxLayout* mainLayout = new QHBoxLayout(this);


    QVBoxLayout* rightSide = new QVBoxLayout(this);

    // initializam widget-ul de lista
    list = new QListWidget();
    mainLayout->addWidget(list);

    mainLayout->addLayout(rightSide);

    btnRent = new QPushButton("Inchiriere rochie");
    rightSide->addWidget(btnRent);

    btnNoSort = new QPushButton("Nesortat");
    rightSide->addWidget(btnNoSort);
    btnSortPrice = new QPushButton("Sortare dupa Pret");
    rightSide->addWidget(btnSortPrice);
    btnSortSize = new QPushButton("Sortare dupa Marime");
    rightSide->addWidget(btnSortSize);
}

void GUI::connectSignals()
{
    // inchiriere rochie
    QObject::connect(btnRent, &QPushButton::clicked, this, [this]
    {
        // QMessageBox::warning(this, "titlu", "something");
        // get the data
        QListWidgetItem *selectedItem = this->list->currentItem();

        if (!selectedItem)
        {
            QMessageBox::warning(this, "Atentie!", "Nicio rochie selectata!");
            return;
        }

        int selectedId = selectedItem->data(Qt::UserRole).toInt();

        if (!this->srv.rent(selectedId))
        {
            QMessageBox::warning(this, "titlu", "rochie indisponibila");
        }
        else
        {
            QMessageBox::about(this, "titlu", "s-a inchiriat rochia");
        }

        reloadList(srv.getAll());

    });

    // sortari:
    QObject::connect(btnNoSort,&QPushButton::clicked, this, [this]
    {
        reloadList(srv.getAll());
    });
    QObject::connect(btnSortPrice,&QPushButton::clicked, this, [this]
    {
        reloadList(srv.getSortedByPrice());
    });
    QObject::connect(btnSortSize,&QPushButton::clicked, this, [this]
    {
        reloadList(srv.getSortedBySize());
    });
}

void GUI::reloadList(const vector<Rochie>& rochii) const
{
    this->list->clear();
    for (const auto& r: rochii)
    {
        QString itemStr = QString::number(r.getId()) + " | " +
                            QString::fromStdString(r.getDenumire()) + " | " +
                            QString::number(r.getPret());

        auto* item = new QListWidgetItem(itemStr);

        item->setData(Qt::UserRole, r.getId());


        if (r.getDisponibila())
        {
            item->setBackground(Qt::darkGreen);
        }else
        {
            item->setBackground(Qt::darkRed);
        }
        list->addItem(item);
    }
}

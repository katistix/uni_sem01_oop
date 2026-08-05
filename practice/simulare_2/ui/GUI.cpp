//
// Created by Paul Tal on 18/05/2026.
//

#include "GUI.h"

#include  <QHBoxLayout>


void GUI::initGUI()
{
    this->setWindowTitle("Masini");

    auto* mainLayout = new QHBoxLayout(this);

    tableWidget = new QTableWidget;
    tableWidget->setColumnCount(5);
    QStringList headers = {"numar", "marca", "an", "pret", "inchiriata"};
    tableWidget->setHorizontalHeaderLabels(headers);
    tableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tableWidget->setSelectionBehavior(QAbstractItemView::SelectRows);

    mainLayout->addWidget(tableWidget);
}

void GUI::connectSignals()
{
}

void GUI::reloadList(const std::vector<Masina>& masini)
{
    this->tableWidget->clear();
    for (auto const& m: masini)
    {
        int row = tableWidget->rowCount(); // pe ce rand inseram (pe ultimul)
        tableWidget->insertRow(row);

        tableWidget->setItem(row,0,new QTableWidgetItem(m.getNumber().data()));
        tableWidget->setItem(row,1,new QTableWidgetItem(m.getMarca().data()));
        tableWidget->setItem(row,2,new QTableWidgetItem(m.getAn()));
        tableWidget->setItem(row,3,new QTableWidgetItem(m.getPret()));
        tableWidget->setItem(row,4,new QTableWidgetItem(m.isInchiriata() ? "True": "False"));

        // color
        for (int col=0;col<tableWidget->columnCount();col++)
        {
            // take the item
            QTableWidgetItem* item = tableWidget->item(row,col);
            if (m.isInchiriata())
            {
                item->setBackground(QBrush(QColorConstants::Svg::darkred));
            }
            else
            {
                item->setBackground(QBrush(QColorConstants::Svg::darkgreen));
            }
        }
    }
}

GUI::GUI(MasinaService &_srv): srv(_srv)
{
    initGUI();
    connectSignals();
    reloadList(srv.getAll());
}

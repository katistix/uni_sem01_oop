//
// Created by Paul Tal on 20/05/2026.
//

#include "GUI.h"

#include <QHBoxLayout>
#include  <QLineEdit>

void GUI::initGUI(){
    auto* mainLayout = new QHBoxLayout(this);

    tableWidget = new QTableWidget(this);
    tableWidget->setColumnCount(5);
    tableWidget->setHorizontalHeaderLabels({"cod", "nume", "specie", "tip consult", "pret"});
    tableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tableWidget->setSelectionBehavior(QAbstractItemView::SelectRows);

    searchLine = new QLineEdit();
    searchLine->setPlaceholderText("search...");

    textEdit = new QTextEdit();
    // textEdit->setEnabled(false);

    countLine = new QLineEdit();
    countLine->setValidator(new QIntValidator(0,999,this));
    countLine->setPlaceholderText("cate programari?");

    codLine = new QLineEdit();
    codLine->setPlaceholderText("codul programarii");

    resultLabel = new QLabel();
    resultLabel->setText("fara rezultat");
    resultButton = new QPushButton("calculeaza");

    auto* rightPanel = new QVBoxLayout();


    rightPanel->addWidget(searchLine);
    rightPanel->addWidget(textEdit);
    rightPanel->addWidget(codLine);
    rightPanel->addWidget(countLine);
    rightPanel->addWidget(resultLabel);
    rightPanel->addWidget(resultButton);

    mainLayout->addWidget(tableWidget);
    mainLayout->addLayout(rightPanel);
}

void GUI::connectSignals()
{
    // cand scriem in search box
    connect(searchLine, &QLineEdit::textChanged, this, [this](const QString& text)
    {
        reloadList(service.getSearchResult(text.toStdString()));
    });

     connect(tableWidget, &QTableWidget::itemSelectionChanged, this, [this]()
     {
         auto selected = tableWidget->selectedItems(); // get the list of items in the row
         if (selected.empty())
         {
             textEdit->clear();
             return;
         }

         // get row contents
         int row = selected[0]->row();
         QString cod = tableWidget->item(row, 0)->text();
         QString nume = tableWidget->item(row, 1)->text();
         QString specie = tableWidget->item(row, 2)->text();
         QString tip = tableWidget->item(row, 3)->text();
         QString pret = tableWidget->item(row, 4)->text();

         textEdit->setPlainText(
            "Cod: " + cod + "\n" +
            "Nume: " + nume + "\n" +
            "Specie: " + specie + "\n" +
            "Tip consult: " + tip + "\n" +
            "Pret: " + pret
            );
     });

    connect(resultButton, &QPushButton::clicked, this, [this](){
        string cod = codLine->text().toStdString();
        int count = countLine->text().toInt();

        double result = service.getResult(cod, count);

        if (result == -1){
            resultLabel->setText("cod inexistent");
            return;
        }

        resultLabel->setText(QString::number(result, 'f', 2));
    });

}

void GUI::reloadList(const vector<Consult>& data)
{
    tableWidget->clearContents();
    tableWidget->setRowCount(0);

    for (const auto& c: data)
    {
        int rowNumber = tableWidget->rowCount();
        tableWidget->insertRow(rowNumber);


        // setam itemele
        tableWidget->setItem(rowNumber, 0, new QTableWidgetItem(c.getCod().data()));
        tableWidget->setItem(rowNumber, 1, new QTableWidgetItem(c.getNume().data()));
        tableWidget->setItem(rowNumber, 2, new QTableWidgetItem(c.getSpecie().data()));
        tableWidget->setItem(rowNumber, 3, new QTableWidgetItem(c.getTip().data()));
        tableWidget->setItem(rowNumber, 4, new QTableWidgetItem(QString::number(c.getPret(), 'f', 2)));
    }
}

GUI::GUI(ConService& _service): service(_service)
{
    initGUI();
    connectSignals();
    reloadList(service.getAll());
}

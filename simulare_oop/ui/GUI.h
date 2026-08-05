//
// Created by Paul Tal on 20/05/2026.
//

#ifndef SIMULARE_OOP_GUI_H
#define SIMULARE_OOP_GUI_H
#include <qwidget.h>

#include "../service/ConService.h"

#include  <QTableWidget>
#include  <QTextEdit>
#include  <QLabel>
#include  <QPushButton>



class GUI:public QWidget
{
    ConService& service;


    // elements

    QTableWidget* tableWidget;
    QLineEdit* searchLine;
    QTextEdit* textEdit;

    // pt programare
    QLineEdit* codLine;
    QLineEdit* countLine;
    QLabel* resultLabel;
    QPushButton* resultButton;




    // private methods
    void initGUI();
    void connectSignals();
    void reloadList(const vector<Consult>& data);

public:
    GUI(ConService& _service);

};


#endif //SIMULARE_OOP_GUI_H

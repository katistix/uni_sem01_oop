//
// Created by Paul Tal on 13/05/2026.
//

#ifndef SIMULARE_211_GUI_H
#define SIMULARE_211_GUI_H

#include <QWidget>
#include <QListWidget>
#include <QPushButton>

#include "../services/Service.h"


class GUI: public QWidget
{
    Service& srv;


    QListWidget* list;
    QPushButton* btnRent;

    // sorting buttons
    QPushButton* btnNoSort;
    QPushButton* btnSortPrice;
    QPushButton* btnSortSize;



    void initGUI();
    void connectSignals();
    void reloadList(const vector<Rochie>& rochii) const;
public:
    explicit GUI(Service &_srv);
};


#endif //SIMULARE_211_GUI_H
